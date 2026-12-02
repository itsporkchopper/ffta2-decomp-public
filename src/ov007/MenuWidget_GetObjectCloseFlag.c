#include "menu_widget_kinds.h"

s32 MenuWidget_GetObjectCloseFlag(MenuWidgetObject *object)
{
    if (object != 0) {
        return object->lifecycleFlags.closed;
    }
    return 1;
}
