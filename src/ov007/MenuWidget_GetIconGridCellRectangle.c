#include "types.h"

void MenuWidget_GetIconGridCellRectangle(u8 *iconGrid, s32 cellIndex, s16 *rectangleOut)
{
    if (iconGrid == 0 || rectangleOut == 0) {
        return;
    }
    rectangleOut[0] = *(s16 *)(iconGrid + 0x90) * (cellIndex % 20);
    rectangleOut[0] = rectangleOut[0] + *(s16 *)(iconGrid + 0x8c);
    rectangleOut[2] = rectangleOut[0] + *(s16 *)(iconGrid + 0x90);
    rectangleOut[1] = *(s16 *)(iconGrid + 0x92) * (cellIndex / 20);
    rectangleOut[1] = rectangleOut[1] + *(s16 *)(iconGrid + 0x8e);
    rectangleOut[3] = rectangleOut[1] + *(s16 *)(iconGrid + 0x92);
}
