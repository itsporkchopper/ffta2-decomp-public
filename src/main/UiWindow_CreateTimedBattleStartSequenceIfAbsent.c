#include "types.h"

extern s32 gUiWindows[];
extern void UiWindow_HandleTimedBattleStartSequenceMessage(void);
extern void UiObj_Create(s32 a, s32 b, void *c, void *d);

void UiWindow_CreateTimedBattleStartSequenceIfAbsent(void)
{
    if (gUiWindows[13] != 0) return;
    UiObj_Create(0, 0x1a8, UiWindow_HandleTimedBattleStartSequenceMessage, 0);
}
