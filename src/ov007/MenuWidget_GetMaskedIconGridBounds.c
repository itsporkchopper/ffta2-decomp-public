#include "menu_widget_grid.h"

typedef struct { s16 left; s16 top; s16 right; s16 bottom; } MenuWidgetGridBounds;

void MenuWidget_GetMaskedIconGridBounds(MenuWidgetMaskedIconList *iconGrid, MenuWidgetGridBounds *boundsOut)
{
    if (iconGrid == 0 || boundsOut == 0) {
        return;
    }
    boundsOut->left = 0;
    boundsOut->top = 0;
    boundsOut->right = iconGrid->cellWidth * MENU_WIDGET_ENTRY_GRID_COLUMN_COUNT;
    boundsOut->right += iconGrid->originX * 2;
    boundsOut->bottom = iconGrid->cellHeight * MENU_WIDGET_ENTRY_GRID_ROW_COUNT;
    boundsOut->bottom += iconGrid->originY * 2;
}
