#include "types.h"

extern s32 gUiWindows[];
extern char gUiWindowDefaultSequenceArguments[];
extern void UiWindow_HandleBattleStartBannerSequenceMessage(void);
extern void UiObj_Create(s32 a, s32 b, void *c, void *d);

void UiWindow_CreateBattleStartBannerSequenceIfAbsent(char *s)
{
    struct { s32 a; char *b; s32 c; } t;

    if (gUiWindows[16] != 0) return;
    if (s == 0) s = gUiWindowDefaultSequenceArguments;
    t.b = s;
    UiObj_Create(0, 0x1c0, UiWindow_HandleBattleStartBannerSequenceMessage, &t);
}
