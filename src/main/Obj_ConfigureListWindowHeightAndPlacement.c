#include "types.h"
typedef struct {
    u8 pad0[0x10];
    s16 windowOriginX;
    s16 windowOriginY;
    u16 windowWidthPixels;
    u8 windowHeightPixels;
    u8 pad17[0x1b0 - 0x17];
    s32 primaryTitleSelector;
    u8 pad1b4[0x20c - 0x1b4];
    s32 secondaryTitleSelector;
    u8 pad210[0x678 - 0x210];
    s32 widthCalculationMode;
    s32 listLayoutMode;
    s32 visibilityTransitionMode;
    s32 frameStyleSelector;
    u8 pad688[0x68d - 0x688];
    u8 visibleChoiceRowCount;
    u8 pad68e[0x694 - 0x68e];
    s16 targetX;
    s16 x696;
    u8 pad698[0x904 - 0x698];
    s16 scrollbarTopInsetPixels;
} ListWindowHeightPlacementPrefixView;
typedef struct {
    u8 pad0[0xc];
    s32 placementCornerMode;
    s16 s10_pad;
    s16 pad12;
    s16 xOffsetPixels;
    s16 yOffsetPixels;
} ListWindowPlacementConfigurationPrefixView;

#pragma opt_common_subs off
void Obj_ConfigureListWindowHeightAndPlacement(ListWindowHeightPlacementPrefixView *listWindow, ListWindowPlacementConfigurationPrefixView *placementConfiguration)
{
    s32 untitledTopInsetPixels, bottomInsetPixels, titledTopInsetPixels;
    if (listWindow->listLayoutMode == 0) {
        if (listWindow->frameStyleSelector == 0) {
            untitledTopInsetPixels = 2;
            bottomInsetPixels = 6;
            titledTopInsetPixels = 0xe;
        } else {
            untitledTopInsetPixels = 4;
            bottomInsetPixels = untitledTopInsetPixels;
            titledTopInsetPixels = 0xd;
        }
        if (listWindow->primaryTitleSelector == 0) listWindow->windowHeightPixels = bottomInsetPixels + (untitledTopInsetPixels + (listWindow->visibleChoiceRowCount << 4));
        else if (listWindow->secondaryTitleSelector == 0) listWindow->windowHeightPixels = bottomInsetPixels + (titledTopInsetPixels + (listWindow->visibleChoiceRowCount << 4));
        else listWindow->windowHeightPixels = bottomInsetPixels + (titledTopInsetPixels * 2 + (listWindow->visibleChoiceRowCount << 4));
    } else if (listWindow->listLayoutMode == 1) {
        listWindow->windowHeightPixels = (listWindow->visibleChoiceRowCount << 4) + 0x18;
    } else if (listWindow->listLayoutMode == 2) {
        listWindow->windowHeightPixels = (listWindow->visibleChoiceRowCount << 4) + 0x17;
    }
    listWindow->scrollbarTopInsetPixels = 0;
    if (listWindow->listLayoutMode == 2) {
        listWindow->scrollbarTopInsetPixels = 0x11;
    } else if (listWindow->primaryTitleSelector == 0) {
        if (listWindow->frameStyleSelector == 0) listWindow->scrollbarTopInsetPixels = 2;
        else listWindow->scrollbarTopInsetPixels = 4;
    } else {
        if (listWindow->frameStyleSelector == 0) listWindow->scrollbarTopInsetPixels = 0xe;
        else listWindow->scrollbarTopInsetPixels = 0xd;
    }
    switch (listWindow->visibilityTransitionMode) {
    case 0:
    case 3:
        if (placementConfiguration->placementCornerMode == 0 || placementConfiguration->placementCornerMode == 2) listWindow->windowOriginX = placementConfiguration->xOffsetPixels;
        else listWindow->windowOriginX = 0x100 - listWindow->windowWidthPixels + placementConfiguration->xOffsetPixels;
        if (placementConfiguration->placementCornerMode == 0 || placementConfiguration->placementCornerMode == 1) listWindow->windowOriginY = placementConfiguration->yOffsetPixels;
        else listWindow->windowOriginY = 0xc0 - listWindow->windowHeightPixels + placementConfiguration->yOffsetPixels;
        listWindow->targetX = 0;
        listWindow->x696 = 0;
        if (listWindow->widthCalculationMode != 3) return;
        listWindow->windowOriginX = 0x80 - (listWindow->windowWidthPixels / 2);
        return;
    case 1:
        listWindow->windowOriginX = 0x100;
        if (placementConfiguration->placementCornerMode == 0 || placementConfiguration->placementCornerMode == 1) listWindow->windowOriginY = placementConfiguration->yOffsetPixels;
        else listWindow->windowOriginY = 0xc0 - listWindow->windowHeightPixels + placementConfiguration->yOffsetPixels;
        listWindow->targetX = 0x100 - listWindow->windowWidthPixels + placementConfiguration->xOffsetPixels;
        listWindow->x696 = 0;
        if (listWindow->widthCalculationMode != 3) return;
        listWindow->targetX = 0x80 - (listWindow->windowWidthPixels / 2);
        return;
    case 2:
        listWindow->windowOriginX = -1 - listWindow->windowWidthPixels;
        if (placementConfiguration->placementCornerMode == 0 || placementConfiguration->placementCornerMode == 1) listWindow->windowOriginY = placementConfiguration->yOffsetPixels;
        else listWindow->windowOriginY = 0xc0 - listWindow->windowHeightPixels + placementConfiguration->yOffsetPixels;
        listWindow->targetX = placementConfiguration->xOffsetPixels;
        listWindow->x696 = 0;
        if (listWindow->widthCalculationMode != 3) return;
        listWindow->targetX = 0x80 - (listWindow->windowWidthPixels / 2);
        return;
    }
}
