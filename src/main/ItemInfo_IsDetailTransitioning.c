#include "types.h"

extern s32 ItemInfo_GetDetailTransitionState(void);

BOOL ItemInfo_IsDetailTransitioning(void)
{
    s32 transitionState = ItemInfo_GetDetailTransitionState();
    if (transitionState == 1 || (u32)(transitionState - 3) <= 1) return 1;
    return 0;
}
