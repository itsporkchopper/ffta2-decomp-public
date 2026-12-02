#include "menu_widget_grid.h"

void MenuWidget_SetEntryGridMaskedIconsVisible(MenuWidgetEntryGrid *grid, u32 visible)
{
    MenuWidgetMaskedIconList *maskedIconList = grid->maskedIconList;
    if (maskedIconList == 0) return;
    maskedIconList->inputFlags.iconsVisible = visible;
}
