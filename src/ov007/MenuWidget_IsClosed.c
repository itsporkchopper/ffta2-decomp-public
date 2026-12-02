#include "menu_widget_kinds.h"

s32 MenuWidget_IsClosed(MenuWidgetObject *widget)
{
    if (widget != 0) { return widget->lifecycleFlags.closed; }
    return 1;
}
