#include "types.h"

extern void UiObj_Create(u32 a, u32 b, void *c, void *d);
extern s32 MenuWidget_HandleTextPanelHostMessage(u8 *a, u32 *b);

void MenuWidget_CreateTextPanelHost(u16 requestOperand, u32 visibilityValue, u32 c)
{
    struct { u16 requestOperand; u32 visibilityValue; u32 c; u32 d; void *initArgs; u32 f; } storage;
    storage.requestOperand = requestOperand;
    storage.visibilityValue = visibilityValue;
    storage.c = c;
    storage.initArgs = &storage;
    UiObj_Create(0, 0x88, MenuWidget_HandleTextPanelHostMessage, &storage.d);
}
