#include "types.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } CursorLoadTaskYieldPrefix;
typedef struct { u8 pad0[2]; u16 textureSizeBlocks16; u8 pad4[2]; u16 paletteSizeBlocks16; } CursorFrameResourceHeader;
typedef struct { u8 pad[4]; s32 textureAddress; s32 paletteAddress; } CursorFrameSetAddresses;
extern u8 gBattleNaDirCursorPath[];
extern s32 FileEntry_HasFreeSlot(void);
extern s32 FileEntry_Open(void *pathAddress);
extern s32 FileEntry_GetSize(s32 entry);
extern CursorFrameResourceHeader *Mem_AllocHeap5(s32 n);
extern void FileEntry_StartRead(s32 entry, CursorFrameResourceHeader *destinationAddress, s32 byteCount);
extern s32 FileEntry_IsDone(s32 entry);
extern void FileEntry_Close(s32 slot);
extern u32 SpriteFrame_GetRuntimeSize(CursorFrameResourceHeader *resource);
extern CursorFrameSetAddresses *Mem_AllocHeap6OrHeap5Tail(u32 sizeBytes);
extern s32 TextureHeap_Alloc(s32 sizeBytes);
extern s32 PaletteHeap_Alloc(s32 sizeBytes);
extern void SpriteFrame_InitRuntime(CursorFrameSetAddresses *frameSet, CursorFrameResourceHeader *resource, s32 textureAddress, s32 paletteAddress);
extern s32 SpriteFrame_QueueTextureUpload(CursorFrameResourceHeader *resource, s32 textureAddress);
extern s32 SpriteFrame_QueuePaletteUpload(CursorFrameResourceHeader *resource, s32 paletteAddress);
extern s32 GraphicsTransferQueue_ContainsTransfer(s32 sourceBuffer, s32 destination);
extern void Mem_Free(CursorFrameResourceHeader *ptr);

#pragma opt_lifetimes off
void BattleVisual_LoadDirectionCursorFrame(CursorFrameSetAddresses **out, CursorLoadTaskYieldPrefix *waitTask)
{
    s32 r6;
    s32 paletteTransferSource;
    CursorFrameSetAddresses *frameSet;
    CursorFrameResourceHeader *frameResource;
    s32 fileSize;
w1:
    if (FileEntry_HasFreeSlot() <= 0) {
        waitTask->yieldCallback(1);
        goto w1;
    }
    r6 = FileEntry_Open(gBattleNaDirCursorPath);
    fileSize = FileEntry_GetSize(r6);
    frameResource = Mem_AllocHeap5(fileSize);
    FileEntry_StartRead(r6, frameResource, fileSize);
w2:
    if (FileEntry_IsDone(r6) == 0) {
        waitTask->yieldCallback(1);
        goto w2;
    }
    FileEntry_Close(r6);
    frameSet = Mem_AllocHeap6OrHeap5Tail(SpriteFrame_GetRuntimeSize(frameResource));
    r6 = TextureHeap_Alloc(frameResource->textureSizeBlocks16 << 4);
    SpriteFrame_InitRuntime(frameSet, frameResource, r6, PaletteHeap_Alloc(frameResource->paletteSizeBlocks16 << 4));
    goto c3;
b3:
    waitTask->yieldCallback(1);
c3:
    if ((r6 = SpriteFrame_QueueTextureUpload(frameResource, frameSet->textureAddress)) == 0) goto b3;
    goto c4;
b4:
    waitTask->yieldCallback(1);
c4:
    if ((paletteTransferSource = SpriteFrame_QueuePaletteUpload(frameResource, frameSet->paletteAddress)) == 0) goto b4;
    do {
        waitTask->yieldCallback(1);
    } while (GraphicsTransferQueue_ContainsTransfer(r6, frameSet->textureAddress) != 0 || GraphicsTransferQueue_ContainsTransfer(paletteTransferSource, frameSet->paletteAddress) != 0);
    Mem_Free(frameResource);
    *out = frameSet;
}
