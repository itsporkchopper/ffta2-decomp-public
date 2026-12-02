#include "menu_widget_grid.h"

extern s32 MenuWidget_FindEntryGridCellIndex(MenuWidgetEntryGrid *grid, u32 entryId);
extern void MenuWidget_SetIconGridSelectionIndex(MenuWidgetMaskedIconList *iconGrid, s32 cellIndex);
extern u32 MenuWidget_SelectGridCell(MenuWidgetEntryGrid *grid, s32 cellIndex, u32 f);

u32 MenuWidget_SelectGridEntryById(MenuWidgetEntryGrid *grid, u32 entryId)
{
    s32 cellIndex = MenuWidget_FindEntryGridCellIndex(grid, entryId);
    if (cellIndex == -1) return 0;
    MenuWidget_SetIconGridSelectionIndex(grid->maskedIconList, cellIndex);
    return MenuWidget_SelectGridCell(grid, cellIndex, 1);
}
