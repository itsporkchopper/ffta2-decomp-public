#include "types.h"
typedef struct { u8 pad[0xc93c]; s8 b; } G;
typedef struct N { u8 pad[0xc]; u32 iconKey; s32 textureAddress; s32 paletteAddress; s32 textureFormat; u16 paletteSpanBytes; u16 textureSizeBytes; } N;
typedef struct { u8 pad[0x100]; N *pendingResources; void *loadedResources; s32 pad2; s32 paletteAddress; } S;
typedef struct { u8 pad[8]; S *renderer; void (*wait)(s32); } O;
extern G *Battle_GetContext(void);
extern void ItemIcon_StartPaletteLoad(s32 a);
extern s32 ItemIcon_PollLoads(void);
extern s32 PaletteHeap_Alloc(s32 a);
extern void ItemIconRenderer_NoopPaletteAllocationFailure(void);
extern s32 ItemIcon_GetPaletteData(void);
extern void TransferQueue_Push(s32 a, s32 b, s32 c, s32 d);
extern s32 GraphicsTransferQueue_ContainsTransfer(s32 a, s32 b);
extern void ItemIcon_UnloadSlot(s32 a);
extern s32 ItemIcon_GetBankIndex(u32 a);
extern void ItemIcon_StartBankLoad(s32 a, s32 b);
extern s32 Mem_AllocHeap5(u32 a);
extern s32 ItemIcon_CopyTextureAndGetPaletteIndex(s32 a, u32 b);
extern s32 TextureHeap_Alloc(u32 a);
extern void Mem_Free(s32 a);
extern void *List_Remove(void *l, void *e);
extern void *List_Prepend(void *l, void *e);
void ItemIconRenderer_LoadTask(O *task)
{
    S *renderer = task->renderer;
    s32 bankIndex;
    s32 textureData;
    s32 paletteIndex;
    N *resource;
    Battle_GetContext()->b++;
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
    Battle_GetContext()->b--;
top:
    resource = renderer->pendingResources;
    if (resource != 0) {
        Battle_GetContext()->b++;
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
        Battle_GetContext()->b--;
        renderer->pendingResources = List_Remove(renderer->pendingResources, resource);
        renderer->loadedResources = List_Prepend(renderer->loadedResources, resource);
    }
    task->wait(1);
    goto top;
}
