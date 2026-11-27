#include "types.h"

extern s32 gUiWindows[];
extern void UiWindow_HandleFiveChoiceMessage(void);
extern void UiObj_Create(s32 a, s32 b, void *c, void *d);

void UiWindow_CreateFiveChoiceWindowIfAbsent(s32 s)
{
    struct { s32 a; s32 b; s32 c; } t;

    if (gUiWindows[4] != 0) return;
    t.b = s;
    UiObj_Create(0, 0x84, UiWindow_HandleFiveChoiceMessage, &t);
}
