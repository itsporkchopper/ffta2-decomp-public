#include "types.h"

extern s32 gUiWindows[];
extern char gUiWindowDefaultSequenceArguments[];
extern void UiWindow_HandleBattleStartTextSequenceMessage(void);
extern void UiObj_Create(s32 a, s32 b, void *c, void *d);

void UiWindow_CreateBattleStartTextSequenceModeOneIfAbsent(char *s)
{
    struct { s32 a; char *b; s32 c; } t;

    if (gUiWindows[15] != 0) return;
    if (s == 0) s = gUiWindowDefaultSequenceArguments;
    t.b = s;
    t.c = 1;
    UiObj_Create(0, 0x20c, UiWindow_HandleBattleStartTextSequenceMessage, &t);
}
