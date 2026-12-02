#ifndef FFTA2_MENU_GRAPHICS_UNIT_STRIP_PRESENTATION_H
#define FFTA2_MENU_GRAPHICS_UNIT_STRIP_PRESENTATION_H

#include "assert_size.h"
#include "types.h"

typedef struct MenuGraphicsUnitStripPresentationState {
    u32 cachedPropertyIconUnit;
    s32 centerScaleUpdateEnabled;
    u8 selectedOrderPosition;
    u8 lastDigitOrderPosition;
    u16 cachedDetailMessageId;
    s32 tensDigitTileIndex;
    s32 onesDigitTileIndex;
    s32 statusTextObjectId;
    s32 detailTextObjectId;
} MenuGraphicsUnitStripPresentationState;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitStripPresentationState, 0x1c);

typedef struct MenuGraphicsUnitStripPresentationBytes {
    u8 cachedStatusFlag;
    u8 displayRestoreDelayCount;
    u8 stripDisplayMode;
} MenuGraphicsUnitStripPresentationBytes;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitStripPresentationBytes, 3);

#endif
