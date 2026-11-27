#include "types.h"

extern s32 gUiWindows[];

s32 UiWindow_IsBattleStartBannerSequenceAbsent(void)
{
    switch (gUiWindows[16]) {
    default: return 0;
    case 0: return 1;
    }
}
