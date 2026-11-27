#include "types.h"

extern s32 gUiWindows[];
extern s32 func_020dfd94(void);
extern void UiObj_HideTree(s32 p);

void UiWindow_HideNumberPair(void)
{
    s32 r;

    if (gUiWindows[10] == 0) return;
    r = func_020dfd94();
    if (r != 0 && r != 5 && r != 6) goto go;
    return;
go:
    UiObj_HideTree(gUiWindows[10]);
}
