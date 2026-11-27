#include "types.h"
extern u32 UiWindow_ReadNumericWindowSourceValue(u8 *);
extern void *UiElement_FindById(void *, s32);
extern void UiNumber_SetValue(void *, s32, u32);
void UiWindow_RefreshDisplayedNumericValue(u8 *o) {
    *(u32 *)(o + 0xc0) = UiWindow_ReadNumericWindowSourceValue(o);
    UiNumber_SetValue(UiElement_FindById(o + 0x24, 15), 0, *(u32 *)(o + 0xc0));
}
