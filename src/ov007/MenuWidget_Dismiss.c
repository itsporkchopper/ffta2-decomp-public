#include "menu_widget_kinds.h"

extern s32 MenuWidget_IsClosed(MenuWidgetObject *widget);
extern void MenuWidget_Destroy(MenuWidgetObject *widget);
extern void MenuWidget_CloseTree(MenuWidgetObject *widget);
void MenuWidget_Dismiss(MenuWidgetObject *widget)
{
    if (widget == 0) return;
    if (MenuWidget_IsClosed(widget) != 0) {
        MenuWidget_Destroy(widget);
        return;
    }
    MenuWidget_CloseTree(widget);
    widget->lifecycleFlags.destroyWhenClosed = 1;
}
