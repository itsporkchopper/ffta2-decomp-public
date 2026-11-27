#include "types.h"

extern s32 gUiWindows[];

s32 UiWindow_IsGameOverSequenceAbsent(void)
{
    switch (gUiWindows[11]) {
    default: return 0;
    case 0: return 1;
    }
}
