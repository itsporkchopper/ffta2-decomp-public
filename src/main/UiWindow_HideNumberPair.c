#include "types.h"

extern s32 gUiWindows[];
extern s32 UiWindow_GetNumberPairLifecycleCode(void);
extern void UiObj_HideTree(s32 treeCursor);

void UiWindow_HideNumberPair(void)
{
    s32 lifecycleCode;

    if (gUiWindows[10] == 0) return;
    lifecycleCode = UiWindow_GetNumberPairLifecycleCode();
    if (lifecycleCode != 0 && lifecycleCode != 5 && lifecycleCode != 6) goto go;
    return;
go:
    UiObj_HideTree(gUiWindows[10]);
}
