#ifndef FFTA2_MENU_GRAPHICS_UNIT_STRIP_MOTION_H
#define FFTA2_MENU_GRAPHICS_UNIT_STRIP_MOTION_H

#include "assert_size.h"
#include "types.h"

typedef struct MenuGraphicsUnitStripMotionState {
    s32 stripState;
    s32 stripScrollMode;
    s32 primaryScaleFx12;
    s32 primaryScaleStepFx12;
    s32 secondaryScaleFx12;
    s32 secondaryScaleStepFx12;
} MenuGraphicsUnitStripMotionState;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitStripMotionState, 0x18);

#endif
