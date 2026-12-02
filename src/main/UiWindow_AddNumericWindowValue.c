#include "types.h"
typedef struct {
    u8 pad[0x84];
    s32 f84;
    s32 f88;
} UiNumericWindowPrefixView;
extern UiNumericWindowPrefixView *UiWindow_FindNumericWindowByKind(s32 windowKind);
extern void SaveData_AdjustBoundedIntCounter(s32 counterDelta);
void UiWindow_AddNumericWindowValue(s32 windowKind, s32 counterDelta)
{
    UiNumericWindowPrefixView *numericWindow = UiWindow_FindNumericWindowByKind(windowKind);
    if (numericWindow == 0) {
        return;
    }
    if (numericWindow->f84 == 0) {
        SaveData_AdjustBoundedIntCounter(counterDelta);
    } else {
        numericWindow->f88 += counterDelta;
    }
}
