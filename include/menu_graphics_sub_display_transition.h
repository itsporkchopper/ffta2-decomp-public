#ifndef FFTA2_MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_H
#define FFTA2_MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_H

#include "assert_size.h"
#include "types.h"

typedef struct MenuGraphicsSubDisplayScrollOffsets {
    s16 transitionOffsetX;
    s16 transitionOffsetY;
} MenuGraphicsSubDisplayScrollOffsets;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsSubDisplayScrollOffsets, 4);

typedef struct MenuGraphicsSubDisplayTransitionControl {
    s32 subBg1TileValueBuffer;
    s32 unitArchiveIndexAddress;
    s32 sharedSubResourcesEnabled;
    s32 mirroredPreviewSequenceComplete;
    s32 subDisplayState;
    s32 unk_18;
    s32 unitResourcePreloadComplete;
    s32 lowerTextTransitionPending;
    s32 unk_24;
    s32 sharedSubDisplaySetupRequested;
    u32 sharedResourceReloadPollCount;
} MenuGraphicsSubDisplayTransitionControl;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsSubDisplayTransitionControl, 0x2c);

extern MenuGraphicsSubDisplayScrollOffsets gMenuGraphicsSubDisplayTransitionOffsetX;

/* The transition unit places its control words immediately after the scroll pair. */
#define MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_CONTROL \
    (*(MenuGraphicsSubDisplayTransitionControl *)(&gMenuGraphicsSubDisplayTransitionOffsetX + 1))

#endif
