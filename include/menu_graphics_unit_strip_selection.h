#ifndef FFTA2_MENU_GRAPHICS_UNIT_STRIP_SELECTION_H
#define FFTA2_MENU_GRAPHICS_UNIT_STRIP_SELECTION_H

#include "assert_size.h"
#include "types.h"

enum {
    MENU_GRAPHICS_UNIT_STRIP_MARKER_COUNT = 20,
    MENU_GRAPHICS_UNIT_STRIP_COLLECTED_CAPACITY = 24,
};

typedef struct MenuGraphicsUnitStripMarkerFlag {
    u8 alternateMarkerSprites : 1;
    u8 unk_1 : 7;
} MenuGraphicsUnitStripMarkerFlag;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitStripMarkerFlag, 1);

typedef struct MenuGraphicsUnitStripMarkerState {
    u8 markerEntryCount;
    u8 markerY;
    s8 markerYStep;
    u8 markerTargetY;
    MenuGraphicsUnitStripMarkerFlag markerFlags[MENU_GRAPHICS_UNIT_STRIP_MARKER_COUNT];
} MenuGraphicsUnitStripMarkerState;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitStripMarkerState, 0x18);

typedef struct MenuGraphicsCollectedUnitStripFlag {
    u8 marked : 1;
    u8 unk_1 : 7;
} MenuGraphicsCollectedUnitStripFlag;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsCollectedUnitStripFlag, 1);

typedef struct MenuGraphicsUnitStripCounts {
    u8 collectedUnitCount;
    u8 archiveVariant;
    u8 previewCount;
    u8 previewScrollStepIndex;
} MenuGraphicsUnitStripCounts;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitStripCounts, 4);

typedef struct MenuGraphicsCollectedUnitStripState {
    s32 units[MENU_GRAPHICS_UNIT_STRIP_COLLECTED_CAPACITY];
    MenuGraphicsCollectedUnitStripFlag flags[MENU_GRAPHICS_UNIT_STRIP_COLLECTED_CAPACITY];
    MenuGraphicsUnitStripCounts counts;
} MenuGraphicsCollectedUnitStripState;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsCollectedUnitStripState, 0x7c);

extern s32 gMenuGraphicsCollectedUnitStripUnits[MENU_GRAPHICS_UNIT_STRIP_COLLECTED_CAPACITY];

void MenuGraphics_SetUnitStripCountAndResetState(u8 stripEntryCount);

#endif
