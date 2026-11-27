#include "types.h"

extern s32 gUiWindows[];

s32 UiWindow_IsBattleStartTextSequenceAbsentForSceneMode(void)
{
    switch (gUiWindows[15]) {
    default: return 0;
    case 0: return 1;
    }
}
