#include "menu_graphics_resource.h"
#include "file_entry_slot.h"
extern u32 FileEntry_IsDone(FileEntrySlot *entry);
extern void FileEntry_Close(FileEntrySlot *slot);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern u8 *Mem_AllocSigned(u32 heapId, u32 signedSize);
extern void Mem_FreeAny(void *ptr);
s32 MenuGraphics_FinishResourceLoad(MenuGraphicsPaletteResource *palette)
{
    u32 heapId;
    FileEntrySlot *fileEntry = (FileEntrySlot *)palette->fileHandle;
    if (fileEntry == 0) return 1;
    if (FileEntry_IsDone(fileEntry) != 0) {
    heapId = 5;
    if (palette->flags & 1) {
        heapId = palette->heapId;
    }
    FileEntry_Close((FileEntrySlot *)palette->fileHandle);
    palette->fileHandle = 0;
    MI_CpuCopy8(palette->readBuffer, &palette->unk_08, 4);
    MI_CpuCopy8(palette->readBuffer + 4, &palette->unk_0c, 4);
    MI_CpuCopy8(palette->readBuffer + 8, &palette->paletteByteCount, 4);
    palette->paletteData = Mem_AllocSigned(heapId, palette->paletteByteCount);
    MI_CpuCopy8(palette->readBuffer + 12, palette->paletteData, palette->paletteByteCount);
    palette->paletteOffset = -1;
    Mem_FreeAny(palette->readBuffer);
    palette->readBuffer = 0;
    return 1;
    }
    return 0;
}
