#include "types.h"
extern s32 abs(s32);
#pragma opt_lifetimes off
u32 BattleVisual_StepArrowOrientation(s32 a, s32 b)
{
    s16 d;
    if (a == b) return a;
    d = b - a;
    if (abs(d) > 8) { d *= -1; }
    if (d > 0) {
        d = a + 1;
        if (d >= 16) d = d - 16;
        return (u8)d;
    }
    d = a - 1;
    if (d < 0) d = d + 16;
    return (u8)d;
}
