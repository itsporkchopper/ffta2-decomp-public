#include "types.h"

extern void MenuWidget_GetIconGridCellRectangle(u8 *iconGrid, s32 cellIndex, s16 *rectangleOut);

void MenuWidget_GetSelectedIconGridCellCenter(u8 *iconGrid, s16 *centerOut)
{
    s16 cellRectangle[4];
    u8 *iconList;
    s32 selectedCellIndex;
    if (iconGrid != 0 && centerOut != 0) {
        iconList = *(u8 **)(iconGrid + 0x88);
        if (iconList == 0) {
            selectedCellIndex = 0;
        } else {
            selectedCellIndex = *(s16 *)(iconList + 0x9e) * (*(s16 *)(iconList + 0xa6) + *(s16 *)(iconList + 0xa4)) + (*(s16 *)(iconList + 0xa8) + *(s16 *)(iconList + 0xa2));
        }
        MenuWidget_GetIconGridCellRectangle(iconGrid, selectedCellIndex, cellRectangle);
        centerOut[0] = cellRectangle[0] + *(s16 *)(iconGrid + 0x90) / 2;
        centerOut[1] = cellRectangle[1] + *(s16 *)(iconGrid + 0x92) / 2;
    }
}
