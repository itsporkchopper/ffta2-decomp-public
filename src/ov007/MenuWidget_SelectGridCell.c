#include "menu_widget_grid.h"

extern void MenuWidget_PopulateItemIconTextList(MenuWidgetObject *window, u32 entryId);
extern void MenuWidget_SetTextPanelHostVisibility(MenuWidgetObject *textPanelHost, u32 visible);
extern u16 MenuWidget_ScrollGridSelectionIntoView(MenuWidgetEntryGrid *gridWindow, u32 animateScroll, u32 b);
extern void MenuWidget_StartGridCellOverlayMove(MenuWidgetEntryGrid *grid, s32 cellIndex, u32 duration);

BOOL MenuWidget_SelectGridCell(MenuWidgetEntryGrid *grid, s32 cellIndex, u32 c)
{
    u16 entryId;
    u32 moveDuration;
    if (grid == 0) {
        return 0;
    }
    if (cellIndex < 0) {
        return 0;
    }
    if (cellIndex >= MENU_WIDGET_ENTRY_GRID_CELL_COUNT) {
        return 0;
    }
    entryId = grid->cells[cellIndex].entryId;
    if (grid->itemIconTextList != 0) {
        MenuWidget_PopulateItemIconTextList(grid->itemIconTextList, entryId);
    }
    if (grid->textPanelHost != 0) {
        MenuWidget_SetTextPanelHostVisibility(grid->textPanelHost, entryId != 0xffff);
    }
    moveDuration = MenuWidget_ScrollGridSelectionIntoView(grid, 1, c);
    if (moveDuration == 0) {
        moveDuration = 4;
    }
    MenuWidget_StartGridCellOverlayMove(grid, cellIndex, moveDuration);
    grid->selectedCellIndex = cellIndex;
    if (entryId != 0xffff) {
        grid->selectedEntryId = entryId;
    }
    grid->touchStartCellIndex = -1;
    return 1;
}
