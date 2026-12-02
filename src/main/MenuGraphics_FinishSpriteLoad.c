#include "menu_graphics_resource.h"
#include "file_entry_slot.h"
extern u32 FileEntry_IsDone(FileEntrySlot *entry);
extern void FileEntry_Close(FileEntrySlot *slot);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void *ResourceHeap_Alloc(u32 heapId, u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u8 *Mem_AllocSigned(u32 heapId, u32 n);
extern void Mem_FreeAny(void *ptr);
#pragma opt_strength_reduction off
s32 MenuGraphics_FinishSpriteLoad(MenuGraphicsSpriteResource *spriteResource)
{
    u32 listIndex;
    u32 spriteIndex;
    u32 readOffset = 0;
    u32 heapId;
    MenuGraphicsSpriteList *spriteList;
    u8 *runtimeSprite;
    u8 *packedSprite;
    FileEntrySlot *fileEntry = (FileEntrySlot *)spriteResource->fileHandle;
    if (fileEntry == 0) return 1;
    if (FileEntry_IsDone(fileEntry) != 0) {
        heapId = 5;
        if (spriteResource->flags & 1) {
            heapId = spriteResource->heapId;
        }
        FileEntry_Close((FileEntrySlot *)spriteResource->fileHandle);
        spriteResource->fileHandle = 0;
        MI_CpuCopy8(spriteResource->readBuffer, &spriteResource->listCount, 4);
        readOffset += 4;
        spriteResource->lists = ResourceHeap_Alloc(4, spriteResource->listCount * sizeof(*spriteResource->lists));
        MI_CpuFill8(spriteResource->lists, 0, spriteResource->listCount * sizeof(*spriteResource->lists));
        listIndex = 0;
        goto icond;
    ibody:
        spriteList = &spriteResource->lists[listIndex];
        MI_CpuCopy8(spriteResource->readBuffer + readOffset, spriteList, 4);
        readOffset += 4;
        if (spriteList->spriteCount != 0) {
            spriteList->sprites = ResourceHeap_Alloc(4, spriteList->spriteCount * sizeof(*spriteList->sprites));
            spriteIndex = 0;
            goto jcond;
        jbody:
            runtimeSprite = (u8 *)&spriteList->sprites[spriteIndex];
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
        MI_CpuCopy8(spriteResource->readBuffer + readOffset, &spriteResource->unk_10, 4);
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
