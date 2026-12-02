#include "ui_object.h"
extern u32 UiWindow_ReadNumericWindowSourceValue(u8 *);
extern void *UiElement_FindById(void *, s32);
extern void UiNumber_SetValue(void *, s32, u32);
void UiWindow_RefreshDisplayedNumericValue(u8 *numericWindow) {
    *(u32 *)(numericWindow + 0xc0) = UiWindow_ReadNumericWindowSourceValue(numericWindow);
    UiNumber_SetValue(UiElement_FindById(&((UiObj *)numericWindow)->elementStorage, 15), 0, *(u32 *)(numericWindow + 0xc0));
}
