#include "types.h"

extern void MenuWidget_GetSelectedIconGridCellCenter(u32 iconGrid, s16 *centerOut);
extern void MenuWidget_GetIconGridCellSize(u32 iconGrid, s16 *sizeOut);
extern s32 FX_Sqrt(s32 radicand);
extern void LineStepper_Init(u8 *lineStepper, s32 startX, s32 startY, s32 endX, s32 endY);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void MenuWidget_ApplyGridScrollOffset(u8 *gridWindow, s32 offsetX, s32 offsetY);

#pragma opt_lifetimes off
u16 MenuWidget_ScrollGridSelectionIntoView(u8 *gridWindow, u32 animateScroll, u32 b)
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
    MenuWidget_GetSelectedIconGridCellCenter(*(u32 *)(gridWindow + 0x720), selectedCellCenter);
    currentOffsetX = *(s16 *)(gridWindow + 0x6d8);
    currentOffsetY = *(s16 *)(gridWindow + 0x6ee);
    centerMinX = 0x2f - currentOffsetX;
    centerMaxX = 0xd1 - currentOffsetX;
    centerMinY = 0x30 - currentOffsetY;
    centerMaxY = 0x5b - currentOffsetY;
    targetOffsetX = -currentOffsetX;
    scrollNeeded = 0;
    if (selectedCellCenter[0] < centerMinX) {
        targetOffsetX = selectedCellCenter[0] - 0x2f;
        if (targetOffsetX < *(s16 *)(gridWindow + 0x6d0)) {
            targetOffsetX = *(s16 *)(gridWindow + 0x6d0);
        }
        scrollNeeded = 1;
    } else if (selectedCellCenter[0] > centerMaxX) {
        targetOffsetX = selectedCellCenter[0] - 0xd1;
        if (targetOffsetX > *(s16 *)(gridWindow + 0x6d4)) {
            targetOffsetX = *(s16 *)(gridWindow + 0x6d4);
        }
        scrollNeeded = 1;
    }
    targetOffsetY = -currentOffsetY;
    if (selectedCellCenter[1] < centerMinY) {
        targetOffsetY = selectedCellCenter[1] - 0x30;
        scrollNeeded = 1;
        if (targetOffsetY < *(s16 *)(gridWindow + 0x6d2)) {
            targetOffsetY = *(s16 *)(gridWindow + 0x6d2);
        }
    } else if (selectedCellCenter[1] > centerMaxY) {
        targetOffsetY = selectedCellCenter[1] - 0x5b;
        scrollNeeded = 1;
        if (targetOffsetY > *(s16 *)(gridWindow + 0x6d6)) {
            targetOffsetY = *(s16 *)(gridWindow + 0x6d6);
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
            MenuWidget_GetIconGridCellSize(*(u32 *)(gridWindow + 0x720), cellSize);
            cellWidthDistanceThreshold = FX_Sqrt((cellSize[0] * (cellSize[0] * 2)) << 12) / 4096;
            gridWindow[0x85] = 0;
            scrollDuration = 4;
            if (scrollDistance > cellWidthDistanceThreshold) {
                if (b != 0) {
                    scrollDuration += scrollDistance / 20;
                    gridWindow[0x85] = 6;
                } else {
                    scrollDuration += scrollDistance / 40;
                }
            }
            if (*(s16 *)(gridWindow + 0x6d8) != targetOffsetX) {
                LineStepper_Init(gridWindow + 0x6d8, *(s16 *)(gridWindow + 0x6d8), 0, (s16)targetOffsetX, scrollDuration);
            }
            if (*(s16 *)(gridWindow + 0x6ee) != targetOffsetY) {
                LineStepper_Init(gridWindow + 0x6ee, *(s16 *)(gridWindow + 0x6ee), 0, (s16)targetOffsetY, scrollDuration);
            }
        } else {
            MI_CpuFill8(gridWindow + 0x6d8, 0, 0x16);
            MI_CpuFill8(gridWindow + 0x6ee, 0, 0x16);
            MenuWidget_ApplyGridScrollOffset(gridWindow, (s16)targetOffsetX, (s16)targetOffsetY);
            gridWindow[0x85] = 0;
        }
    }
    return scrollDuration;
}
