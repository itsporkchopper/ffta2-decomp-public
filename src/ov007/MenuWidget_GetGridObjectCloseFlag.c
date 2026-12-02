#include "menu_widget_grid.h"

s32 MenuWidget_GetGridObjectCloseFlag(MenuWidgetObject *gridObject)
{
    if (gridObject != 0) return gridObject->lifecycleFlags.closed;
    return 1;
}
