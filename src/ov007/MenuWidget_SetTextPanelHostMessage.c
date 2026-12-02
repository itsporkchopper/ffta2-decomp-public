#include "menu_widget_kinds.h"

extern void UiTextPanel_SetMessageById(s32 panelId, u32 messageId);

void MenuWidget_SetTextPanelHostMessage(MenuWidgetTextPanelHost *host, s16 messageId)
{
    host->messageId = messageId;
    UiTextPanel_SetMessageById(0x70, messageId);
}
