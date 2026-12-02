#include "menu_widget_grid.h"

extern u32 MenuWidget_FindAdjacentGridEntryByOrder(MenuWidgetEntryGrid *grid, u32 findPrevious);

u32 MenuWidget_GetPreviousGridEntryId(MenuWidgetEntryGrid *grid)
{
    if (grid == 0) return 0xffff;
    if (grid->widget.kind != MENU_WIDGET_KIND_ENTRY_GRID) return 0xffff;
    return MenuWidget_FindAdjacentGridEntryByOrder(grid, 1);
}
