#include "types.h"

extern u8 *gUiWindows[];

s32 UiWindow_GetNumberPairLifecycleCode(void)
{
    u8 *numberPairWindow = gUiWindows[10];

    if (numberPairWindow == 0) return 0;
    switch (numberPairWindow[0x7c]) {
    case 0: return 1;
    case 1: return 3;
    case 2: return 4;
    case 3: return 5;
    default: return 0;
    }
}
