#include "menu_widget_kinds.h"
extern void MenuWidget_SetContentViewGate(MenuWidgetContentLists *contentLists, u32 enabled);
void MenuWidget_SetCompositeContentViewGate(MenuWidgetCompositeMenu *compositeMenu, u32 enabled)
{
    MenuWidgetContentLists *contentLists;
    if (compositeMenu == 0 || (contentLists = compositeMenu->contentLists) == 0) return;
    MenuWidget_SetContentViewGate(contentLists, enabled);
}
