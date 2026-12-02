#include "types.h"
extern u8 *UiWindow_FindNumericWindowByKind(s32 windowKind);
extern void UiWindow_RequestNumericWindowClose(u8 *o);
void UiWindow_RequestNumericWindowCloseByKind(s32 windowKind)
{
    u8 *numericWindow = UiWindow_FindNumericWindowByKind(windowKind);
    if (numericWindow == 0) {
        return;
    }
    UiWindow_RequestNumericWindowClose(numericWindow);
}
