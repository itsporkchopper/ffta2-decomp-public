#include "menu_widget_grid.h"

extern u32 MenuWidget_SelectGridEntryById(MenuWidgetEntryGrid *grid, u32 entryId);

u32 MenuWidget_TrySelectGridEntryById(MenuWidgetEntryGrid *grid, u32 entryId)
{
    if (grid == 0) return 0;
    if (grid->widget.kind != MENU_WIDGET_KIND_ENTRY_GRID) return 0;
    return MenuWidget_SelectGridEntryById(grid, entryId);
}
