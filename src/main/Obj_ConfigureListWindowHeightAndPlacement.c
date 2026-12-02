#include "obj_window.h"
typedef struct {
    u8 pad0[0xc];
    s32 placementCornerMode;
    s16 s10_pad;
    s16 pad12;
    s16 xOffsetPixels;
    s16 yOffsetPixels;
} ListWindowPlacementConfigurationPrefixView;

#pragma opt_common_subs off
void Obj_ConfigureListWindowHeightAndPlacement(ObjListWindow *listWindow, ListWindowPlacementConfigurationPrefixView *placementConfiguration)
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
        if (listWindow->base.titles[0].titleSelector == 0) listWindow->base.height = bottomInsetPixels + (untitledTopInsetPixels + (listWindow->visibleChoiceRowCount << 4));
        else if (listWindow->base.titles[1].titleSelector == 0) listWindow->base.height = bottomInsetPixels + (titledTopInsetPixels + (listWindow->visibleChoiceRowCount << 4));
        else listWindow->base.height = bottomInsetPixels + (titledTopInsetPixels * 2 + (listWindow->visibleChoiceRowCount << 4));
    } else if (listWindow->listLayoutMode == 1) {
        listWindow->base.height = (listWindow->visibleChoiceRowCount << 4) + 0x18;
    } else if (listWindow->listLayoutMode == 2) {
        listWindow->base.height = (listWindow->visibleChoiceRowCount << 4) + 0x17;
    }
    listWindow->scrollbarTopInsetPixels = 0;
    if (listWindow->listLayoutMode == 2) {
        listWindow->scrollbarTopInsetPixels = 0x11;
    } else if (listWindow->base.titles[0].titleSelector == 0) {
        if (listWindow->frameStyleSelector == 0) listWindow->scrollbarTopInsetPixels = 2;
        else listWindow->scrollbarTopInsetPixels = 4;
    } else {
        if (listWindow->frameStyleSelector == 0) listWindow->scrollbarTopInsetPixels = 0xe;
        else listWindow->scrollbarTopInsetPixels = 0xd;
    }
    switch (listWindow->visibilityTransitionMode) {
    case 0:
    case 3:
        if (placementConfiguration->placementCornerMode == 0 || placementConfiguration->placementCornerMode == 2) listWindow->base.x = placementConfiguration->xOffsetPixels;
        else listWindow->base.x = 0x100 - listWindow->base.width + placementConfiguration->xOffsetPixels;
        if (placementConfiguration->placementCornerMode == 0 || placementConfiguration->placementCornerMode == 1) listWindow->base.y = placementConfiguration->yOffsetPixels;
        else listWindow->base.y = 0xc0 - listWindow->base.height + placementConfiguration->yOffsetPixels;
        listWindow->targetX = 0;
        listWindow->unk_696 = 0;
        if (listWindow->widthCalculationMode != 3) return;
        listWindow->base.x = 0x80 - (listWindow->base.width / 2);
        return;
    case 1:
        listWindow->base.x = 0x100;
        if (placementConfiguration->placementCornerMode == 0 || placementConfiguration->placementCornerMode == 1) listWindow->base.y = placementConfiguration->yOffsetPixels;
        else listWindow->base.y = 0xc0 - listWindow->base.height + placementConfiguration->yOffsetPixels;
        listWindow->targetX = 0x100 - listWindow->base.width + placementConfiguration->xOffsetPixels;
        listWindow->unk_696 = 0;
        if (listWindow->widthCalculationMode != 3) return;
        listWindow->targetX = 0x80 - (listWindow->base.width / 2);
        return;
    case 2:
        listWindow->base.x = -1 - listWindow->base.width;
        if (placementConfiguration->placementCornerMode == 0 || placementConfiguration->placementCornerMode == 1) listWindow->base.y = placementConfiguration->yOffsetPixels;
        else listWindow->base.y = 0xc0 - listWindow->base.height + placementConfiguration->yOffsetPixels;
        listWindow->targetX = placementConfiguration->xOffsetPixels;
        listWindow->unk_696 = 0;
        if (listWindow->widthCalculationMode != 3) return;
        listWindow->targetX = 0x80 - (listWindow->base.width / 2);
        return;
    }
}
