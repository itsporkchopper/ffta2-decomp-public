#include "menu_widget_grid.h"

extern u32 MenuWidget_ReadEntryGridResult(MenuWidgetEntryGrid *grid, void *resultOut);

u32 MenuWidget_TryReadEntryGridResult(MenuWidgetEntryGrid *grid, void *resultOut)
{
    if (grid == 0) return 0;
    switch (grid->widget.kind) {
    case MENU_WIDGET_KIND_ENTRY_GRID:
        return MenuWidget_ReadEntryGridResult(grid, resultOut);
    case MENU_WIDGET_KIND_SCROLL_INDICATOR:
    case MENU_WIDGET_KIND_ITEM_ICON_TEXT_LIST:
    case MENU_WIDGET_KIND_MASKED_ICON_LIST:
    case MENU_WIDGET_KIND_LIST_HOST:
        break;
    }
    return 0;
}
