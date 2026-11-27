#include "types.h"

extern s32 gUiWindows[];

s32 UiWindow_IsMessageIndexSelectionWindowAbsent(void)
{
    switch (gUiWindows[14]) {
    default: return 0;
    case 0: return 1;
    }
}
