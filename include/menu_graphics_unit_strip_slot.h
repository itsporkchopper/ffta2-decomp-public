#ifndef FFTA2_MENU_GRAPHICS_UNIT_STRIP_SLOT_H
#define FFTA2_MENU_GRAPHICS_UNIT_STRIP_SLOT_H

#include "unit_actor_status_icon_animation.h"

enum {
    MENU_GRAPHICS_UNIT_STRIP_SLOT_COUNT = 9,
    MENU_GRAPHICS_UNIT_STRIP_CENTER_SLOT = 4,
};

typedef struct MenuGraphicsUnitStripSlot {
    s32 unit;
    s16 drawX;
    s16 drawY;
    s16 yVelocity;
    s16 targetX;
    s16 xStep;
    u8 unk_0e[2];
    UnitActorStatusIconAnimation statusIcons;
    u8 affineIndex;
    u8 alternateSpriteVariant : 1;
    u8 unk_2d_1 : 7;
    u8 unk_2e[2];
} MenuGraphicsUnitStripSlot;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitStripSlot, 0x30);

void MenuGraphics_RebuildUnitStatusIconSelection(UnitActorStatusIconAnimation *statusIcons, s32 unit);

#endif
