#include "menu_widget_grid.h"

s32 MenuWidget_IsGridObjectReady(MenuWidgetObject *object)
{
    if (object != 0) return object->lifecycleFlags.ready;
    return 1;
}
