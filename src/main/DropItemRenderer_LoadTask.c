#include "types.h"

typedef struct { u8 pad[8]; u8 *renderer; void (*wait)(s32); } A;
typedef struct { u8 pad[2]; u16 textureSizeBlocks16; u8 pad2[2]; u16 paletteSizeBlocks16; } Q;
extern u8 gBattleNaBinDropItemPath[];
extern void Mem_AllocHeap5Tail(void);
extern void DropItemRenderer_DrawTask(void);
extern Q *File_ReadWithAllocator(void *, s32 *, void *, void *);
extern u32 SpriteFrame_GetRuntimeSize(void *resource);
extern s32 Mem_AllocHeap5(s32 signedSize);
extern s32 TextureHeap_Alloc(s32);
extern s32 PaletteHeap_Alloc(s32);
extern void SpriteFrame_InitRuntime(s32, Q *, s32, s32);
extern s32 SpriteFrame_QueueTextureUpload(Q *, s32);
extern s32 GraphicsTransferQueue_ContainsTransfer(s32, s32);
extern s32 SpriteFrame_QueuePaletteUpload(Q *, s32);
extern void Mem_Free(Q *);
extern u8 *Task_Create(s32, void *, s32, s32);

void DropItemRenderer_LoadTask(A *task)
{
    s32 fileSize;
    s32 textureSource;
    s32 frameRuntime;
    s32 x;
    s32 paletteAddress;
    u8 *renderer;
    Q *resource;
    renderer = task->renderer;
    resource = File_ReadWithAllocator(gBattleNaBinDropItemPath, &fileSize, task, (void *)Mem_AllocHeap5Tail);
    if (resource == 0) {
        *(s32 *)(renderer + 0xe0) = -1;
        return;
    }
    frameRuntime = Mem_AllocHeap5(SpriteFrame_GetRuntimeSize(resource));
    x = TextureHeap_Alloc(resource->textureSizeBlocks16 << 4);
    paletteAddress = PaletteHeap_Alloc(resource->paletteSizeBlocks16 << 4);
    SpriteFrame_InitRuntime(frameRuntime, resource, x, paletteAddress);
    goto c1;
b1: task->wait(1);
c1: if ((textureSource = SpriteFrame_QueueTextureUpload(resource, x)) == 0) goto b1;
    goto c2;
b2: task->wait(1);
c2: if (GraphicsTransferQueue_ContainsTransfer(textureSource, x) != 0) goto b2;
    goto c3;
b3: task->wait(1);
c3: if ((x = SpriteFrame_QueuePaletteUpload(resource, paletteAddress)) == 0) goto b3;
    goto c4;
b4: task->wait(1);
c4: if (GraphicsTransferQueue_ContainsTransfer(x, paletteAddress) != 0) goto b4;
    Mem_Free(resource);
    task->wait(1);
    *(s32 *)(renderer + 0xe0) = frameRuntime;
    {
        u8 *drawTask = Task_Create(6, (void *)DropItemRenderer_DrawTask, 0, 0xb5);
        *(u8 **)(renderer + 0xe4) = drawTask;
        *(u8 **)(drawTask + 8) = renderer;
    }
}
