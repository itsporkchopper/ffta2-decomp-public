#pragma opt_propagation off
#pragma opt_lifetimes off
#include "ui_object.h"
typedef struct {
    UiObj base;
    u8 unk_7c[0x2]; s16 fixedPointValue;
} UiFixedPointValueWindowPrefixView;
typedef struct { u32 pad[6]; UiFixedPointValueWindowPrefixView *fixedPointValueWindow; } UiWindowsRegistryPrefixView;
extern UiWindowsRegistryPrefixView gUiWindows;
extern void *UiElement_FindById(void *, u32);
extern void UiNumber_UpdateDigitImages(void *, u32, u32, u32, s32);
void UiWindow_SetFixedPointValue(s32 fixedPointValue)
{
    s32 displayedNumber;
    if (gUiWindows.fixedPointValueWindow == 0) return;
    gUiWindows.fixedPointValueWindow->fixedPointValue = fixedPointValue;
    if (fixedPointValue < 0) fixedPointValue = 0;
    displayedNumber = fixedPointValue / 16;
    if (displayedNumber > 99) displayedNumber = 99;
    UiNumber_UpdateDigitImages(UiElement_FindById(&gUiWindows.fixedPointValueWindow->base.elementStorage, 2), 3, 2, 0, displayedNumber);
    displayedNumber = (fixedPointValue % 16 * 10) / 16;
    UiNumber_UpdateDigitImages(UiElement_FindById(&gUiWindows.fixedPointValueWindow->base.elementStorage, 5), 3, 1, 0, displayedNumber);
}
