#ifndef FFTA2_MENU_GRAPHICS_UNIT_STRIP_CONTROL_H
#define FFTA2_MENU_GRAPHICS_UNIT_STRIP_CONTROL_H

#include "assert_size.h"
#include "task.h"

typedef union {
    u32 packed;
    struct {
        u32 orderDigitsEnabled : 1;
        u32 statusDisplayEnabled : 1;
        u32 unitDetailsEnabled : 1;
        u32 scrollIndicatorsEnabled : 1;
        u32 stripScrollingEnabled : 1;
        u32 bit5 : 1;
        u32 stripUpdatesSuspended : 1;
        u32 bit7 : 1;
        u32 unitPreviewPresentationActive : 1;
        u32 stripSpriteGroupsAbsent : 1;
        u32 bit10 : 1;
        u32 bit11 : 1;
        u32 unk_12_31 : 20;
    } bits;
} MenuGraphicsUnitStripControlFlags;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitStripControlFlags, 4);

typedef struct {
    TaskRecord *previewTaskHandle;
    MenuGraphicsUnitStripControlFlags flags;
} MenuGraphicsUnitStripControlState;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitStripControlState, 8);

#endif
