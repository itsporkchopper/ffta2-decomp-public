#include "menu_widget_grid.h"

extern void MenuWidget_GetIconGridCellRectangle(MenuWidgetMaskedIconList *iconGrid, s32 cellIndex, s16 *rectangleOut);
extern void MenuWidget_StartOscillatingCellOverlayMove(MenuWidgetObject *cellOverlay, s32 targetX, s32 targetY, u32 duration);
extern void MenuWidget_StartCellOverlayMove(MenuWidgetObject *cellOverlay, s32 targetX, s32 targetY, u32 duration);

void MenuWidget_StartGridCellOverlayMove(MenuWidgetEntryGrid *grid, s32 cellIndex, u32 duration)
{
    s16 cellRectangle[4];
    if (grid->maskedIconList != 0 && grid->oscillatingCellOverlay != 0) {
        MenuWidget_GetIconGridCellRectangle(grid->maskedIconList, cellIndex, cellRectangle);
        MenuWidget_StartOscillatingCellOverlayMove(grid->oscillatingCellOverlay, cellRectangle[0], cellRectangle[1], duration);
        MenuWidget_StartCellOverlayMove(grid->cellOverlay, cellRectangle[0], cellRectangle[1], duration);
    }
}
