#include "battle_context.h"
typedef struct ItemIconResource { u8 pad[0xc]; u32 iconKey; s32 textureAddress; s32 paletteAddress; s32 textureFormat; u16 paletteSpanBytes; u16 textureSizeBytes; } ItemIconResource;
typedef struct { u8 pad[0x100]; ItemIconResource *pendingResources; void *loadedResources; s32 pad2; s32 paletteAddress; } ItemIconRendererView;
typedef struct { u8 pad[8]; ItemIconRendererView *renderer; void (*wait)(s32); } ItemIconLoadTaskView;
extern BattleContext *Battle_GetContext(void);
extern void ItemIcon_StartPaletteLoad(s32 heapId);
extern s32 ItemIcon_PollLoads(void);
extern s32 PaletteHeap_Alloc(s32 sizeBytes);
extern void ItemIconRenderer_NoopPaletteAllocationFailure(void);
extern s32 ItemIcon_GetPaletteData(void);
extern void TransferQueue_Push(s32 a, s32 b, s32 c, s32 d);
extern s32 GraphicsTransferQueue_ContainsTransfer(s32 sourceBuffer, s32 destination);
extern void ItemIcon_UnloadSlot(s32 slotIndex);
extern s32 ItemIcon_GetBankIndex(u32 itemId);
extern void ItemIcon_StartBankLoad(s32 idx, s32 heapId);
extern s32 Mem_AllocHeap5(u32 signedSize);
extern s32 ItemIcon_CopyTextureAndGetPaletteIndex(s32 dst, u32 itemId);
extern s32 TextureHeap_Alloc(u32 sizeBytes);
extern void Mem_Free(s32 ptr);
extern void *List_Remove(void *head, void *node);
extern void *List_Prepend(void *head, void *node);
void ItemIconRenderer_LoadTask(ItemIconLoadTaskView *task)
{
    ItemIconRendererView *renderer = task->renderer;
    s32 bankIndex;
    s32 textureData;
    s32 paletteIndex;
    ItemIconResource *resource;
    Battle_GetContext()->runtimeActivityCount++;
    ItemIcon_StartPaletteLoad(5);
    goto c1;
w1:
    task->wait(1);
c1:
    if (ItemIcon_PollLoads() == 0) goto w1;
    renderer->paletteAddress = PaletteHeap_Alloc(0x60);
    if (renderer->paletteAddress == -1) ItemIconRenderer_NoopPaletteAllocationFailure();
    TransferQueue_Push(1, renderer->paletteAddress, ItemIcon_GetPaletteData(), 0x60);
    do {
        task->wait(1);
    } while (GraphicsTransferQueue_ContainsTransfer(ItemIcon_GetPaletteData(), renderer->paletteAddress) != 0);
    ItemIcon_UnloadSlot(3);
    Battle_GetContext()->runtimeActivityCount--;
top:
    resource = renderer->pendingResources;
    if (resource != 0) {
        Battle_GetContext()->runtimeActivityCount++;
        bankIndex = ItemIcon_GetBankIndex((u16)resource->iconKey);
        ItemIcon_StartBankLoad(bankIndex, 5);
        goto c2;
w2:
        task->wait(1);
c2:
        if (ItemIcon_PollLoads() == 0) goto w2;
        resource->textureFormat = 3;
        resource->textureSizeBytes = 0x80;
        resource->paletteSpanBytes = 0x20;
        textureData = Mem_AllocHeap5(resource->textureSizeBytes);
        paletteIndex = ItemIcon_CopyTextureAndGetPaletteIndex(textureData, (u16)resource->iconKey);
        resource->textureAddress = TextureHeap_Alloc(resource->textureSizeBytes);
        resource->paletteAddress = renderer->paletteAddress + resource->paletteSpanBytes * paletteIndex;
        TransferQueue_Push(0, resource->textureAddress, textureData, resource->textureSizeBytes);
        do {
            task->wait(1);
        } while (GraphicsTransferQueue_ContainsTransfer(textureData, resource->textureAddress) != 0);
        ItemIcon_UnloadSlot(bankIndex);
        Mem_Free(textureData);
        Battle_GetContext()->runtimeActivityCount--;
        renderer->pendingResources = List_Remove(renderer->pendingResources, resource);
        renderer->loadedResources = List_Prepend(renderer->loadedResources, resource);
    }
    task->wait(1);
    goto top;
}
