#ifndef FFTA2_MENU_GRAPHICS_SUB_DISPLAY_TEXT_H
#define FFTA2_MENU_GRAPHICS_SUB_DISPLAY_TEXT_H

#include "assert_size.h"
#include "types.h"

typedef struct MenuGraphicsSubDisplayTextIds {
    s32 lowerTextObjectId;
    s32 lowerTextTransitionUsesResourceReset;
    s32 upperLabelTextObjectId;
    s32 messageLineTextObjectId;
} MenuGraphicsSubDisplayTextIds;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsSubDisplayTextIds, 0x10);

/* The linker names this record for its first object ID. */
extern MenuGraphicsSubDisplayTextIds gMenuGraphicsLowerSubDisplayTextObjectId;

#endif
