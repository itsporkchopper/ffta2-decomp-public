#ifndef FFTA2_MENU_GRAPHICS_UNIT_STRIP_SHIFT_H
#define FFTA2_MENU_GRAPHICS_UNIT_STRIP_SHIFT_H

#include "menu_graphics_unit_strip_slot.h"

enum { MENU_GRAPHICS_QUEUED_UNIT_STRIP_SHIFT_COUNT = 24 };

typedef struct MenuGraphicsQueuedUnitStripShift {
    u8 active;
    u8 unk_01[3];
    s32 scrollMode;
    s32 units[MENU_GRAPHICS_UNIT_STRIP_SLOT_COUNT];
    u8 shiftStepCount;
    u8 shiftStepIndex;
    u8 unk_2e[2];
} MenuGraphicsQueuedUnitStripShift;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsQueuedUnitStripShift, 0x30);

s32 MenuGraphics_ShiftUnitStripEntries(s32 scrollMode, s32 *replacementUnits, s32 shiftWeightFx12);

#endif
