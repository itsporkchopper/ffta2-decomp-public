#include "menu_widget_grid.h"
extern BOOL MenuWidget_IsGridScrollInProgress(MenuWidgetEntryGrid *grid);

BOOL MenuWidget_CanProcessGridInput(MenuWidgetEntryGrid *grid)
{
    MenuWidgetLifecycleFlags *lifecycleFlags;
    MenuWidgetEntryGridFlowFlags *flowFlags;
    if (grid == 0) {
        return 0;
    }
    lifecycleFlags = &grid->widget.lifecycleFlags;
    if (lifecycleFlags->ready == 0) {
        return 0;
    }
    if (lifecycleFlags->closeRequested) {
        return 0;
    }
    if (lifecycleFlags->closing) {
        return 0;
    }
    flowFlags = &grid->flowFlags;
    if (flowFlags->closingDetails) {
        return 0;
    }
    if (flowFlags->openingDetails) {
        return 0;
    }
    if (flowFlags->closingChildren) {
        return 0;
    }
    if (MenuWidget_IsGridScrollInProgress(grid)) {
        return 0;
    }
    if (grid->scrollDelayCounter) {
        return 0;
    }
    return grid->entryMessageRequest == 0;
}
