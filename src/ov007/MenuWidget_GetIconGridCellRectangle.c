#include "menu_widget_grid.h"

void MenuWidget_GetIconGridCellRectangle(MenuWidgetMaskedIconList *iconGrid, s32 cellIndex, s16 *rectangleOut)
{
    if (iconGrid == 0 || rectangleOut == 0) {
        return;
    }
    rectangleOut[0] = iconGrid->cellWidth * (cellIndex % MENU_WIDGET_ENTRY_GRID_COLUMN_COUNT);
    rectangleOut[0] = rectangleOut[0] + iconGrid->originX;
    rectangleOut[2] = rectangleOut[0] + iconGrid->cellWidth;
    rectangleOut[1] = iconGrid->cellHeight * (cellIndex / MENU_WIDGET_ENTRY_GRID_COLUMN_COUNT);
    rectangleOut[1] = rectangleOut[1] + iconGrid->originY;
    rectangleOut[3] = rectangleOut[1] + iconGrid->cellHeight;
}
