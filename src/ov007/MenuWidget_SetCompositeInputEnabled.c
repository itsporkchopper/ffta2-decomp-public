#include "menu_widget_kinds.h"
extern void MenuWidget_SetCompositeContentViewGate(u8 *compositeMenu, u32 enabled);
void MenuWidget_SetCompositeInputEnabled(MenuWidgetCompositeMenu *compositeMenu, u32 inputEnabled)
{
    if (compositeMenu == 0) return;
    if (compositeMenu->widget.kind != MENU_WIDGET_KIND_COMPOSITE_MENU) return;
    MenuWidget_SetCompositeContentViewGate((u8 *)compositeMenu, inputEnabled != 0);
    compositeMenu->flags.inputEnabled = inputEnabled;
}
