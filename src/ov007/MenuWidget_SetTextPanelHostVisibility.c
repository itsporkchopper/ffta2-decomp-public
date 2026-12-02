#include "menu_widget_kinds.h"
extern void UiObj_SetVisible(MenuWidgetTextPanelHost *object, u32 visibilityValue);
extern void UiTextPanel_SetContentVisibleById(u32 panelId, u32 visible);

void MenuWidget_SetTextPanelHostVisibility(MenuWidgetTextPanelHost *textPanelHost, u32 visible)
{
    textPanelHost->flags.hidden = (visible == 0);
    UiObj_SetVisible(textPanelHost, visible ? 1 : 0);
    UiTextPanel_SetContentVisibleById(0x70, visible ? 1 : 0);
}
