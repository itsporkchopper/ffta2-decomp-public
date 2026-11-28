#include "types.h"

extern void UiObj_Create(u32 existingObject, u32 objectSize, void *messageHandler, void *initialMessage);
extern s32 MenuWidget_HandleTextPanelHostMessage(u8 *host, u32 *message);

void MenuWidget_CreateTextPanelHost(u16 requestOperand, u32 visibilityValue, u32 c)
{
    struct { u16 requestOperand; u32 visibilityValue; u32 c; u32 d; void *initArgs; u32 f; } textPanelCreationStorage;
    textPanelCreationStorage.requestOperand = requestOperand;
    textPanelCreationStorage.visibilityValue = visibilityValue;
    textPanelCreationStorage.c = c;
    textPanelCreationStorage.initArgs = &textPanelCreationStorage;
    UiObj_Create(0, 0x88, MenuWidget_HandleTextPanelHostMessage, &textPanelCreationStorage.d);
}
