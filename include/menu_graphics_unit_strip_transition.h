#ifndef FFTA2_MENU_GRAPHICS_UNIT_STRIP_TRANSITION_H
#define FFTA2_MENU_GRAPHICS_UNIT_STRIP_TRANSITION_H

#include "menu_graphics_unit_strip_slot.h"

enum { MENU_GRAPHICS_TRANSITION_UNIT_COUNT = 12 };

typedef struct MenuGraphicsTransitionUnitFlags {
    u8 enemySide : 1;
    u8 guest : 1;
    u8 unitFlag9 : 1;
    u8 knockedOut : 1;
    u8 previewEnabled : 1;
    u8 unk_5 : 3;
} MenuGraphicsTransitionUnitFlags;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsTransitionUnitFlags, 1);

typedef struct MenuGraphicsUnitListTransition {
    u8 transitionPending;
    u8 transitionUnitCount;
    u8 unk_02[2];
    u32 transitionUnits[MENU_GRAPHICS_TRANSITION_UNIT_COUNT];
    u32 replacementUnits[MENU_GRAPHICS_UNIT_STRIP_SLOT_COUNT];
    MenuGraphicsTransitionUnitFlags unitFlags[MENU_GRAPHICS_TRANSITION_UNIT_COUNT];
} MenuGraphicsUnitListTransition;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitListTransition, 0x64);

void MenuGraphics_StartUnitStripUnitListTransition(u32 *unitList, s32 unitCount, u8 allowPreview);

#endif
