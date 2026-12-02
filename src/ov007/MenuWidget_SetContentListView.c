#include "menu_widget_kinds.h"
extern void MenuWidget_RefreshContentListView(MenuWidgetContentLists *window);
void MenuWidget_SetContentListView(MenuWidgetContentLists *window, u32 viewIndex) {
    if (viewIndex < MENU_WIDGET_CONTENT_VIEW_COUNT) {
        window->viewIndex = viewIndex;
        MenuWidget_RefreshContentListView(window);
    }
}
