#include "menu_widget_grid.h"

u32 MenuWidget_GetCurrentGridCellEntryId(MenuWidgetEntryGrid *grid)
{
    s32 selectedCellIndex;
    if (grid == 0) return 0xffff;
    if (grid->widget.kind != MENU_WIDGET_KIND_ENTRY_GRID) return 0xffff;
    selectedCellIndex = grid->selectedCellIndex;
    if (selectedCellIndex >= MENU_WIDGET_ENTRY_GRID_CELL_COUNT) return 0xffff;
    return grid->cells[selectedCellIndex].entryId;
}
