#include "menu_widget_grid.h"

extern void MenuWidget_GetSelectedIconGridCellCenter(MenuWidgetMaskedIconList *iconGrid, s16 *centerOut);
extern void MenuWidget_GetIconGridCellSize(MenuWidgetMaskedIconList *iconGrid, s16 *sizeOut);
extern s32 FX_Sqrt(s32 radicand);
extern void LineStepper_Init(LineStepper *lineStepper, s32 startX, s32 startY, s32 endX, s32 endY);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void MenuWidget_ApplyGridScrollOffset(MenuWidgetEntryGrid *gridWindow, s32 offsetX, s32 offsetY);

#pragma opt_lifetimes off
u16 MenuWidget_ScrollGridSelectionIntoView(MenuWidgetEntryGrid *gridWindow, u32 animateScroll, u32 b)
{
    s16 selectedCellCenter[2];
    s16 cellSize[2];
    s16 currentOffsetX, currentOffsetY;
    s32 centerMinX, centerMaxX, centerMinY, centerMaxY;
    s32 targetOffsetX;
    s32 targetOffsetY;
    s16 scrollDuration = 0;
    s32 scrollNeeded;
    u32 scrollDistance;
    s32 cellWidthDistanceThreshold;
    MenuWidget_GetSelectedIconGridCellCenter(gridWindow->maskedIconList, selectedCellCenter);
    currentOffsetX = gridWindow->scrollStepperX.currentX;
    currentOffsetY = gridWindow->scrollStepperY.currentX;
    centerMinX = 0x2f - currentOffsetX;
    centerMaxX = 0xd1 - currentOffsetX;
    centerMinY = 0x30 - currentOffsetY;
    centerMaxY = 0x5b - currentOffsetY;
    targetOffsetX = -currentOffsetX;
    scrollNeeded = 0;
    if (selectedCellCenter[0] < centerMinX) {
        targetOffsetX = selectedCellCenter[0] - 0x2f;
        if (targetOffsetX < gridWindow->scrollMinX) {
            targetOffsetX = gridWindow->scrollMinX;
        }
        scrollNeeded = 1;
    } else if (selectedCellCenter[0] > centerMaxX) {
        targetOffsetX = selectedCellCenter[0] - 0xd1;
        if (targetOffsetX > gridWindow->scrollMaxX) {
            targetOffsetX = gridWindow->scrollMaxX;
        }
        scrollNeeded = 1;
    }
    targetOffsetY = -currentOffsetY;
    if (selectedCellCenter[1] < centerMinY) {
        targetOffsetY = selectedCellCenter[1] - 0x30;
        scrollNeeded = 1;
        if (targetOffsetY < gridWindow->scrollMinY) {
            targetOffsetY = gridWindow->scrollMinY;
        }
    } else if (selectedCellCenter[1] > centerMaxY) {
        targetOffsetY = selectedCellCenter[1] - 0x5b;
        scrollNeeded = 1;
        if (targetOffsetY > gridWindow->scrollMaxY) {
            targetOffsetY = gridWindow->scrollMaxY;
        }
    }
    if (scrollNeeded != 0) {
        targetOffsetX = -targetOffsetX;
        targetOffsetY = -targetOffsetY;
        if (animateScroll != 0) {
            s32 offsetXDeltaMagnitude = targetOffsetX - currentOffsetX;
            s32 offsetYDeltaMagnitude;
            if (offsetXDeltaMagnitude < 0) {
                offsetXDeltaMagnitude = -offsetXDeltaMagnitude;
            }
            offsetYDeltaMagnitude = targetOffsetY - currentOffsetY;
            if (offsetYDeltaMagnitude < 0) {
                offsetYDeltaMagnitude = -offsetYDeltaMagnitude;
            }
            scrollDistance = FX_Sqrt((offsetXDeltaMagnitude * offsetXDeltaMagnitude + offsetYDeltaMagnitude * offsetYDeltaMagnitude) << 12) / 4096;
            MenuWidget_GetIconGridCellSize(gridWindow->maskedIconList, cellSize);
            cellWidthDistanceThreshold = FX_Sqrt((cellSize[0] * (cellSize[0] * 2)) << 12) / 4096;
            gridWindow->scrollDelayCounter = 0;
            scrollDuration = 4;
            if (scrollDistance > cellWidthDistanceThreshold) {
                if (b != 0) {
                    scrollDuration += scrollDistance / 20;
                    gridWindow->scrollDelayCounter = 6;
                } else {
                    scrollDuration += scrollDistance / 40;
                }
            }
            if (gridWindow->scrollStepperX.currentX != targetOffsetX) {
                LineStepper_Init(&gridWindow->scrollStepperX, gridWindow->scrollStepperX.currentX, 0, (s16)targetOffsetX, scrollDuration);
            }
            if (gridWindow->scrollStepperY.currentX != targetOffsetY) {
                LineStepper_Init(&gridWindow->scrollStepperY, gridWindow->scrollStepperY.currentX, 0, (s16)targetOffsetY, scrollDuration);
            }
        } else {
            MI_CpuFill8(&gridWindow->scrollStepperX, 0, sizeof(LineStepper));
            MI_CpuFill8(&gridWindow->scrollStepperY, 0, sizeof(LineStepper));
            MenuWidget_ApplyGridScrollOffset(gridWindow, (s16)targetOffsetX, (s16)targetOffsetY);
            gridWindow->scrollDelayCounter = 0;
        }
    }
    return scrollDuration;
}
