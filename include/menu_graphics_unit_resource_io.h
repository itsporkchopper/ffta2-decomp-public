#ifndef FFTA2_MENU_GRAPHICS_UNIT_RESOURCE_IO_H
#define FFTA2_MENU_GRAPHICS_UNIT_RESOURCE_IO_H

#include "file_entry_slot.h"

u8 *MenuGraphics_BeginUnitResourceRead(void *unit, FileEntrySlot **fileEntryInOut,
                                      u32 *readByteCountOut, u8 *readBuffer);
s32 MenuGraphics_PollUnitResourceRead(FileEntrySlot **fileEntryInOut, void *paletteOut,
                                     u8 *imageCountOut, u8 *readBuffer);
void MenuGraphics_CopyUnitImageFromReadBuffer(void *imageDestination, u8 **readBufferInOut,
                                             s32 imageIndex, s32 freeBuffer);

#endif
