#include "types.h"

extern s32 gUiWindows[];

s32 UiWindow_IsTimedBattleStartSequenceAbsent(void)
{
    switch (gUiWindows[13]) {
    default: return 0;
    case 0: return 1;
    }
}
