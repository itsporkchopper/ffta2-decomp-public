#pragma opt_propagation off
#include "types.h"
typedef struct { u32 f0; void *f4; } P;
typedef struct { u8 b[27]; } S27;
typedef struct { u16 f0; u16 pad; P *spriteFrameRuntime; } O;
typedef struct { u8 pad[0xc]; void (*wait)(s32); } TaskYieldPrefixView;
extern const S27 gBattleArrowCardPath;
extern const char gBattleArrowPathFmt[];
extern void MI_CpuFill8(void *, u32, u32);
extern s32 FileEntry_HasFreeSlot(void);
extern void OS_SPrintf(char *, const char *, s32);
extern void *FileEntry_Open(char *);
extern u32 FileEntry_GetSize(void *);
extern u16 *Mem_AllocHeap5(u32);
extern void FileEntry_StartRead(void *, void *, u32);
extern s32 FileEntry_IsDone(void *);
extern void FileEntry_Close(void *);
extern u32 SpriteFrame_GetRuntimeSize(void *);
extern P *Mem_AllocHeap6OrHeap5Tail(u32);
extern u32 TextureHeap_Alloc(u32);
extern void SpriteFrame_InitRuntime(P *, void *, u32, u32);
extern void *SpriteFrame_QueueTextureUpload(void *, void *);
extern s32 GraphicsTransferQueue_ContainsTransfer(void *, void *);
extern void Mem_Free(void *);
void BattleVisual_LoadArrowFrame(O *arrowFrame, s32 arrowFrameIndex, TaskYieldPrefixView *yieldContext, u32 paletteAddress)
{
    char filePath[0x104];
    void *fileEntry;
    u32 byteCount;
    u16 *frameFileData;
    void *textureTransfer;
    MI_CpuFill8(arrowFrame, 0, 0x148);
    while (FileEntry_HasFreeSlot() <= 0) ;
    if (arrowFrameIndex < 0) {
        S27 *dst = (S27 *)filePath; const S27 *src = &gBattleArrowCardPath; *dst = *src;
    } else {
        OS_SPrintf(filePath, gBattleArrowPathFmt, arrowFrameIndex + 1);
    }
    fileEntry = FileEntry_Open(filePath);
    byteCount = FileEntry_GetSize(fileEntry);
    frameFileData = Mem_AllocHeap5(byteCount);
    FileEntry_StartRead(fileEntry, frameFileData, byteCount);
    for (;;) {
        if (FileEntry_IsDone(fileEntry) != 0) break;
        yieldContext->wait(1);
    }
    FileEntry_Close(fileEntry);
    byteCount = SpriteFrame_GetRuntimeSize(frameFileData);
    arrowFrame->spriteFrameRuntime = Mem_AllocHeap6OrHeap5Tail(byteCount);
    SpriteFrame_InitRuntime(arrowFrame->spriteFrameRuntime, frameFileData, TextureHeap_Alloc(frameFileData[1] << 4), paletteAddress);
    goto c1;
b1:
    yieldContext->wait(1);
c1:
    textureTransfer = SpriteFrame_QueueTextureUpload(frameFileData, arrowFrame->spriteFrameRuntime->f4);
    if (textureTransfer == 0) goto b1;
b2:
    yieldContext->wait(1);
    if (GraphicsTransferQueue_ContainsTransfer(textureTransfer, arrowFrame->spriteFrameRuntime->f4) != 0) goto b2;
    Mem_Free(frameFileData);
    if (arrowFrameIndex < 0) arrowFrame->f0 = 2;
    else arrowFrame->f0 = 1;
}
