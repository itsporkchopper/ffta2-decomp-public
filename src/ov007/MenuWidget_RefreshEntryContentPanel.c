#include "menu_widget_kinds.h"

extern void MenuWidget_UpdateEntryPanelImages(MenuWidgetContentPanel *window, s32 displayFlag);
extern void MenuWidget_UpdateEntryPanelTextAndNumbers(MenuWidgetContentPanel *window, s32 displayFlag);

void MenuWidget_RefreshEntryContentPanel(MenuWidgetContentPanel *window)
{
    MenuWidget_UpdateEntryPanelImages(window, 1);
    MenuWidget_UpdateEntryPanelTextAndNumbers(window, 1);
}
