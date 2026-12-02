#include "menu_widget_kinds.h"

s32 MenuWidget_IsReady(MenuWidgetObject *widget)
{
    if (widget != 0) { return widget->lifecycleFlags.ready; }
    return 1;
}
