#include "menu_widget_kinds.h"
extern u32 UiObj_SetHitTestEnabled(u32 object, u32 enabled);
u32 MenuWidget_SetNestedListHitTestEnabled(MenuWidgetListSelectionHost *listSelectionHost, u32 enabled)
{
    return UiObj_SetHitTestEnabled((u32)listSelectionHost->contentList->listState, enabled != 0);
}
