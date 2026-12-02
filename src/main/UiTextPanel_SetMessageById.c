#include "ui_object.h"
typedef struct {
    UiObj base;
    u8 unk_7c[0x6]; u16 messageId;
} UiTextPanelMessageView;
extern UiTextPanelMessageView *UiTextPanel_FindById(s32);
extern void *UiElement_FindById(void *, u32);
extern void UiText_SetMessage(void *, u32, u32);
void UiTextPanel_SetMessageById(s32 panelId, u32 messageId)
{
    UiTextPanelMessageView *panel = UiTextPanel_FindById(panelId);
    if (panel == 0) return;
    panel->messageId = messageId;
    UiText_SetMessage(UiElement_FindById(&panel->base.elementStorage, 2), messageId, 0);
}
