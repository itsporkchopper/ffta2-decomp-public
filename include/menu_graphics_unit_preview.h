#ifndef FFTA2_MENU_GRAPHICS_UNIT_PREVIEW_H
#define FFTA2_MENU_GRAPHICS_UNIT_PREVIEW_H

#include "assert_size.h"
#include "file_entry_slot.h"

enum { MENU_GRAPHICS_UNIT_PREVIEW_COUNT = 6 };

struct Unit;

typedef struct MenuGraphicsUnitPreviewState {
    s32 state;
    struct Unit *unit;
    s32 spriteYFx12;
    s32 spriteYStepFx12;
    FileEntrySlot *fileEntry;
    u32 readByteCount;
    u8 *readBuffer;
    u32 imageTransferByteOffset;
    s32 overlayYFx12;
    u8 unk_24[4];
} MenuGraphicsUnitPreviewState;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitPreviewState, 0x28);

extern MenuGraphicsUnitPreviewState gMenuGraphicsFirstUnitPreviewState[MENU_GRAPHICS_UNIT_PREVIEW_COUNT];

#endif
