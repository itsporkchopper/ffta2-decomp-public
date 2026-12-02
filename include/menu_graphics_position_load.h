#ifndef MENU_GRAPHICS_POSITION_LOAD_H
#define MENU_GRAPHICS_POSITION_LOAD_H

#include "file_entry_slot.h"

typedef struct {
    FileEntrySlot *fileEntry;
    u32 *loadBuffer;
} MenuGraphicsPositionLoadState;

extern MenuGraphicsPositionLoadState gMenuGraphicsSubResourcePositionLoadState;

#endif
