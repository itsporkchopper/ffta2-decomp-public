#include "menu_widget_grid.h"

extern void MenuWidget_SetMaskedIconListScrollOffset(MenuWidgetMaskedIconList *maskedIconList, s32 offsetX, s32 offsetY);
extern void MenuWidget_SetListHostScrollOffset(MenuWidgetObject *listHost, s32 offsetX, s32 offsetY);
extern void MenuWidget_SetScrollIndicatorVisibility(MenuWidgetObject *scrollIndicator, u32 indicatorIndex, u32 visible);
extern void MenuWidget_SetOscillatingCellOverlayOrigin(MenuWidgetObject *cellOverlay, s32 originX, s32 originY);
extern void MenuWidget_SetCellOverlayOrigin(MenuWidgetObject *cellOverlay, s32 originX, s32 originY);

void MenuWidget_ApplyGridScrollOffset(MenuWidgetEntryGrid *grid, s32 offsetX, s32 offsetY)
{
    s32 scrollX;
    s32 scrollY;
    MenuWidget_SetMaskedIconListScrollOffset(grid->maskedIconList, offsetX, offsetY);
    MenuWidget_SetListHostScrollOffset(grid->listHost, offsetX, offsetY);
    scrollX = -offsetX;
    scrollY = -offsetY;
    MenuWidget_SetScrollIndicatorVisibility(grid->scrollIndicator, 0, scrollX > grid->scrollMinX);
    MenuWidget_SetScrollIndicatorVisibility(grid->scrollIndicator, 1, scrollX < grid->scrollMaxX);
    MenuWidget_SetScrollIndicatorVisibility(grid->scrollIndicator, 2, scrollY > grid->scrollMinY);
    MenuWidget_SetScrollIndicatorVisibility(grid->scrollIndicator, 3, scrollY < grid->scrollMaxY);
    grid->scrollX = scrollX;
    grid->scrollY = scrollY;
    if (grid->maskedIconList != 0 && grid->oscillatingCellOverlay != 0) {
        MenuWidget_SetOscillatingCellOverlayOrigin(grid->oscillatingCellOverlay, offsetX, offsetY);
        MenuWidget_SetCellOverlayOrigin(grid->cellOverlay, offsetX, offsetY);
    }
}
