#include "types.h"
extern s32 abs(s32);
#pragma opt_lifetimes off
u32 BattleVisual_StepArrowOrientation(s32 currentOrientationIndex, s32 desiredOrientationIndex)
{
    s16 d;
    if (currentOrientationIndex == desiredOrientationIndex) return currentOrientationIndex;
    d = desiredOrientationIndex - currentOrientationIndex;
    if (abs(d) > 8) { d *= -1; }
    if (d > 0) {
        d = currentOrientationIndex + 1;
        if (d >= 16) d = d - 16;
        return (u8)d;
    }
    d = currentOrientationIndex - 1;
    if (d < 0) d = d + 16;
    return (u8)d;
}
