#include "menu_widget_grid.h"

s32 MenuWidget_FindEntryGridCellIndex(MenuWidgetEntryGrid *grid, u32 entryId)
{
    s32 i;
    if (grid == 0) return -1;
    i = 0;
    goto cond;
body:
    if (entryId == grid->cells[i].entryId) return i;
    i++;
cond:
    if (i < MENU_WIDGET_ENTRY_GRID_CELL_COUNT) goto body;
    return -1;
}
