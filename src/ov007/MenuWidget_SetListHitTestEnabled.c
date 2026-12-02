#include "menu_widget_kinds.h"
extern void UiObj_SetHitTestEnabled(struct UiList *object, u8 enabled);
void MenuWidget_SetListHitTestEnabled(MenuWidgetContentLists *contentLists, u8 enabled)
{
    if (contentLists == 0) return;
    UiObj_SetHitTestEnabled(contentLists->previewList, enabled);
}
