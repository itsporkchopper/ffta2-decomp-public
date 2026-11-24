#include "types.h"

extern s32 gUiWindows[];
extern void func_020dced4(void);
extern void UiObj_Create(s32 a, s32 b, void *c, void *d);

void func_020dfcc0(void)
{
    if (gUiWindows[11] != 0) return;
    UiObj_Create(0, 0x1b0, func_020dced4, 0);
}
