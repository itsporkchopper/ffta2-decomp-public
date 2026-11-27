#include "types.h"

extern s32 gUiWindows[];

s32 UiWindow_IsFiveChoiceWindowAbsent(void)
{
    switch (gUiWindows[4]) {
    default: return 0;
    case 0: return 1;
    }
}
