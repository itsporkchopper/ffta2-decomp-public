#pragma opt_lifetimes off
#include "types.h"
void UnitActor_SelectNextStatusIcon(u8 *p, u32 *bits)
{
    s32 i; u32 start;
    start = *p; i = start;
    if (bits[0] == 0 && bits[1] == 0 && bits[2] == 0) {
        return;
    }
    i = (u8)(i + 1);
    if (i == 0x49) {
        i = 0;
    }
    goto cond;
body:
    if (bits[(u8)(i >> 5)] & (1 << (i & 0x1f))) {
        goto done;
    }
    i = (u8)(i + 1);
    if (i == 0x49) {
        i = 0;
    }
cond:
    if (i != start) {
        goto body;
    }
done:
    *p = i;
}
