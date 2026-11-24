#include "types.h"
extern s32 Direction_WrapCycleIndex(s32);
extern const u8 gDirectionCycle[];
s32 Direction_FindCycleIndex(s32 a, u32 b, s32 c)
{
    s32 i;
    if (a < 0 || a >= 4) return 0;
    if (b >= 4) return 0;
    i = Direction_WrapCycleIndex(a);
    for (;;) {
        if (i < 0) i = 3;
        if ((u32)i >= 4) i = 0;
        if (gDirectionCycle[i] == b) return a;
        i += c;
        a += c;
    }
}
