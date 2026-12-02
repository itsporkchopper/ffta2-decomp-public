#include "menu_graphics_unit_resource_io.h"
extern s32 FileEntry_IsDone(void *entry);
extern void FileEntry_Close(void *slot);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
s32 MenuGraphics_PollUnitResourceRead(FileEntrySlot **fileEntryInOut, void *paletteOut, u8 *imageCountOut, u8 *readBuffer)
{
    if (FileEntry_IsDone(*fileEntryInOut) != 0) {
        FileEntry_Close(*fileEntryInOut);
        *fileEntryInOut = 0;
        if (paletteOut != 0) MI_CpuCopy8(readBuffer, paletteOut, 0x20);
        if (imageCountOut != 0) *imageCountOut = readBuffer[0x20];
        return 1;
    }
    return 0;
}
