#include "types.h"

extern s32 gUiWindows[];

s32 UiWindow_IsBattleClearSequenceAbsent(void)
{
    switch (gUiWindows[12]) {
    default: return 0;
    case 0: return 1;
    }
}
