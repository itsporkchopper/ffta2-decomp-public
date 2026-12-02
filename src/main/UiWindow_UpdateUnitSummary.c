#include "ui_object.h"

extern s32 UiElement_FindById(void *elementStorage, s32 n);
extern s32 Unit_GetProperty(s32 unit, s32 n);
extern void UiNumber_SetValue(s32 element, s32 flags, s32 value);
extern void UiText_SetMessage(s32 a, u32 b, s32 c);

void UiWindow_UpdateUnitSummary(u8 *self)
{
    s32 element;
    u16 messageId;

    element = UiElement_FindById(&((UiObj *)self)->elementStorage, 8);
    UiNumber_SetValue(element, 0, Unit_GetProperty(*(s32 *)(self + 0x80), 0xe));
    element = UiElement_FindById(&((UiObj *)self)->elementStorage, 0xb);
    messageId = Unit_GetProperty(*(s32 *)(self + 0x80), 9);
    UiText_SetMessage(element, messageId, 0);
    element = UiElement_FindById(&((UiObj *)self)->elementStorage, 0xc);
    messageId = Unit_GetProperty(*(s32 *)(self + 0x80), 6) + 0x3e8;
    UiText_SetMessage(element, messageId, 0);
}
