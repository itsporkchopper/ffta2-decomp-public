#include "menu_widget_kinds.h"

extern void *UiObj_Create(u32 existingObject, u32 objectSize, void *messageHandler, void *initialMessage);
extern s32 MenuWidget_HandleTextPanelHostMessage(MenuWidgetTextPanelHost *host, u32 *message);

MenuWidgetTextPanelHost *MenuWidget_CreateTextPanelHost(u16 requestOperand, u32 visibilityValue, u32 layoutResource)
{
    struct { u16 requestOperand; u32 visibilityValue; u32 c; u32 d; void *initArgs; u32 f; } textPanelCreationStorage;
    textPanelCreationStorage.requestOperand = requestOperand;
    textPanelCreationStorage.visibilityValue = visibilityValue;
    textPanelCreationStorage.c = layoutResource;
    textPanelCreationStorage.initArgs = &textPanelCreationStorage;
    return UiObj_Create(0, sizeof(MenuWidgetTextPanelHost), MenuWidget_HandleTextPanelHostMessage, &textPanelCreationStorage.d);
}
