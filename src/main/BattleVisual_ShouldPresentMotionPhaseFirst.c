#include "types.h"

#pragma opt_strength_reduction off
s32 BattleVisual_ShouldPresentMotionPhaseFirst(u8 *steps, s32 n) {
    u8 *e = steps + 4;
    s32 i = 0;
    goto cond;
body:
    {
        u32 f = *(u16 *)(e + i * 0x38);
        if (f & 0x400) return 1;
        if (f & 0x8000) return 0;
        if (f & 2) return 1;
        if (f & 0x40) return 0;
    }
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
