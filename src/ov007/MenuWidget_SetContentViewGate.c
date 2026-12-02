#include "menu_widget_kinds.h"
extern void MenuWidget_RefreshContentListView(void *window);
void MenuWidget_SetContentViewGate(MenuWidgetContentLists *window, u32 enabled) {
    if (window != 0) {
        window->viewFlags.contentViewEnabled = enabled;
        MenuWidget_RefreshContentListView(window);
    }
}
