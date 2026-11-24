#include "types.h"
typedef struct { u8 spriteCount; u8 pad[3]; u8 *sprites; } E;
typedef struct { u32 fileHandle; u8 *readBuffer; u32 listCount; E *lists; u32 f10, textureByteCount; u8 *textureData; s32 textureOffset; u32 f20; u32 f24; } O;
extern s32 FileEntry_IsDone(void);
extern void FileEntry_Close(u32 h);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void *ResourceHeap_Alloc(u32 a, u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u8 *Mem_AllocSigned(u32 a, u32 n);
extern void Mem_FreeAny(void *p);
#pragma opt_strength_reduction off
s32 MenuGraphics_FinishSpriteLoad(O *spriteResource)
{
    u32 listIndex;
    u32 spriteIndex;
    u32 readOffset = 0;
    u32 heapId;
    E *spriteList;
    u8 *runtimeSprite;
    u8 *packedSprite;
    if (spriteResource->fileHandle == 0) {
        return 1;
    }
    if (FileEntry_IsDone() != 0) {
        heapId = 5;
        if (spriteResource->f24 & 1) {
            heapId = spriteResource->f20;
        }
        FileEntry_Close(spriteResource->fileHandle);
        spriteResource->fileHandle = 0;
        MI_CpuCopy8(spriteResource->readBuffer, &spriteResource->listCount, 4);
        readOffset += 4;
        spriteResource->lists = ResourceHeap_Alloc(4, spriteResource->listCount * 8);
        MI_CpuFill8(spriteResource->lists, 0, spriteResource->listCount * 8);
        listIndex = 0;
        goto icond;
    ibody:
        spriteList = &spriteResource->lists[listIndex];
        MI_CpuCopy8(spriteResource->readBuffer + readOffset, spriteList, 4);
        readOffset += 4;
        if (spriteList->spriteCount != 0) {
            spriteList->sprites = ResourceHeap_Alloc(4, spriteList->spriteCount * 16);
            spriteIndex = 0;
            goto jcond;
        jbody:
            runtimeSprite = spriteList->sprites + spriteIndex * 16;
            packedSprite = spriteResource->readBuffer + readOffset;
            MI_CpuCopy8(packedSprite, runtimeSprite, 10);
            MI_CpuCopy8(packedSprite + 11, runtimeSprite + 10, 3);
            MI_CpuCopy8(packedSprite + 15, runtimeSprite + 13, 3);
            readOffset += 20;
            spriteIndex++;
        jcond:
            if (spriteIndex < spriteList->spriteCount) goto jbody;
        }
        listIndex++;
    icond:
        if (listIndex < spriteResource->listCount) goto ibody;
        MI_CpuCopy8(spriteResource->readBuffer + readOffset, &spriteResource->f10, 4);
        MI_CpuCopy8(spriteResource->readBuffer + (readOffset + 4), &spriteResource->textureByteCount, 4);
        spriteResource->textureData = Mem_AllocSigned(heapId, spriteResource->textureByteCount);
        MI_CpuCopy8(spriteResource->readBuffer + (readOffset + 8), spriteResource->textureData, spriteResource->textureByteCount);
        spriteResource->textureOffset = -1;
        Mem_FreeAny(spriteResource->readBuffer);
        spriteResource->readBuffer = 0;
        return 1;
    }
    return readOffset;
}
