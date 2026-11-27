#include "types.h"

extern s32 gUiWindows[];
extern void UiWindow_HandleSavedCounterAdjustmentMessage(void);
extern void UiObj_Create(s32 a, s32 b, void *c, void *d);

void UiWindow_CreateSavedCounterAdjustmentWindow(s32 s)
{
    struct { s32 a; s32 b; s32 c; } t;

    if (gUiWindows[3] != 0) return;
    t.b = s;
    UiObj_Create(0, 0x84, UiWindow_HandleSavedCounterAdjustmentMessage, &t);
}
