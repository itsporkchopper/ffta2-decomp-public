#include "menu_widget_grid.h"

extern s32 MenuWidget_FindEntryGridCellIndex(MenuWidgetEntryGrid *grid, u32 entryId);

u32 MenuWidget_GetEntryGridDisplayCode(MenuWidgetEntryGrid *grid, u32 entryId)
{
    s32 i;
    if (grid == 0) return 0;
    if (grid->widget.kind != MENU_WIDGET_KIND_ENTRY_GRID) return 0;
    i = MenuWidget_FindEntryGridCellIndex(grid, entryId);
    if (i == -1) return MENU_WIDGET_ENTRY_GRID_EMPTY_DISPLAY_CODE;
    return grid->cells[i].displayCode;
}
