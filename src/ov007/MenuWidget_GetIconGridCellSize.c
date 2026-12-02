#include "menu_widget_grid.h"

void MenuWidget_GetIconGridCellSize(MenuWidgetMaskedIconList *iconGrid, s16 *sizeOut)
{
    if (iconGrid == 0 || sizeOut == 0) {
        return;
    }
    sizeOut[0] = iconGrid->cellWidth;
    sizeOut[1] = iconGrid->cellHeight;
}
