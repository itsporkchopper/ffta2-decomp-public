#include "menu_graphics_resource.h"
#include "file_entry_slot.h"
extern u32 FileEntry_IsDone(FileEntrySlot *entry);
extern void FileEntry_Close(FileEntrySlot *slot);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern s32 Mem_AllocByCategory(s32 signedSize, s32 category);
extern u32 MenuGraphics_AcquireCharacterStagingBuffer(u32 size);
extern s32 Mem_AllocSigned(s32 heapId, s32 signedSize);
extern void Mem_FreeAny(void *ptr);
s32 MenuGraphics_FinishCharacterLoad(MenuGraphicsCharacterResource *characters)
{
    FileEntrySlot *fileEntry = (FileEntrySlot *)characters->fileHandle;
    if (fileEntry == 0) return 1;
    if (FileEntry_IsDone(fileEntry) != 0) {
        FileEntry_Close((FileEntrySlot *)characters->fileHandle);
        characters->fileHandle = 0;
        MI_CpuCopy8(characters->readBuffer, &characters->unk_08, 4);
        MI_CpuCopy8(characters->readBuffer + 4, &characters->unk_0c, 4);
        MI_CpuCopy8(characters->readBuffer + 8, &characters->unk_10, 4);
        MI_CpuCopy8(characters->readBuffer + 12, &characters->characterByteCount, 4);
        if (characters->allocByCategory == 1) {
            characters->characterData = (u8 *)Mem_AllocByCategory(characters->characterByteCount, 0);
        } else if (characters->allocStagingBuffer == 1) {
            characters->characterData = (u8 *)MenuGraphics_AcquireCharacterStagingBuffer(characters->characterByteCount);
        } else {
            characters->characterData = (u8 *)Mem_AllocSigned(5, characters->characterByteCount);
        }
        MI_CpuCopy8(characters->readBuffer + 16, characters->characterData, characters->characterByteCount);
        characters->characterOffset = -1;
        Mem_FreeAny(characters->readBuffer);
        characters->readBuffer = 0;
        return 1;
    }
    return 0;
}
