#include "menu_widget_grid.h"

u32 MenuWidget_GetStoredGridEntryId(MenuWidgetEntryGrid *grid)
{
    if (grid == 0) return 0xffff;
    if (grid->widget.kind != MENU_WIDGET_KIND_ENTRY_GRID) return 0xffff;
    return grid->selectedEntryId;
}
