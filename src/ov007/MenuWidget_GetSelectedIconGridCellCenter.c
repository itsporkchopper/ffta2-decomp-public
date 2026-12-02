#include "menu_widget_grid.h"
#include "ui_list.h"

extern void MenuWidget_GetIconGridCellRectangle(MenuWidgetMaskedIconList *iconGrid, s32 cellIndex, s16 *rectangleOut);

void MenuWidget_GetSelectedIconGridCellCenter(MenuWidgetMaskedIconList *iconGrid, s16 *centerOut)
{
    s16 cellRectangle[4];
    UiList *iconList;
    s32 selectedCellIndex;
    if (iconGrid != 0 && centerOut != 0) {
        iconList = iconGrid->list;
        if (iconList == 0) {
            selectedCellIndex = 0;
        } else {
            selectedCellIndex = iconList->columnCount * (iconList->scrollRow + iconList->cursorRow) + (iconList->scrollColumn + iconList->cursorColumn);
        }
        MenuWidget_GetIconGridCellRectangle(iconGrid, selectedCellIndex, cellRectangle);
        centerOut[0] = cellRectangle[0] + iconGrid->cellWidth / 2;
        centerOut[1] = cellRectangle[1] + iconGrid->cellHeight / 2;
    }
}
