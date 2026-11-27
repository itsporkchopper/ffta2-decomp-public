#include "types.h"

extern s32 gUiWindows[];

s32 UiWindow_IsSavedCounterAdjustmentWindowAbsent(void)
{
    switch (gUiWindows[3]) {
    default: return 0;
    case 0: return 1;
    }
}
