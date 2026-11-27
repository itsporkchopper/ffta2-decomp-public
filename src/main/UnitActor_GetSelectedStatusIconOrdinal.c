#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"
typedef struct {
    u32 w[3];
    u32 f0c;
    u32 f10;
    u8 b14;
    u8 b15;
} S;
u32 UnitActor_GetSelectedStatusIconOrdinal(S *p)
{
    s32 w;
    s32 b;
    u8 n;
    n = 0;
    w = 0;
    goto cw;
bw:
    b = 0;
    goto cb;
bb:
    if (p->w[w] & (1 << b)) {
        n = (u8)(n + 1);
    }
    if (p->b15 == b + w * 32) {
        return n;
    }
    b++;
cb:
    if (b < 0x20) {
        goto bb;
    }
    w++;
cw:
    if (w < 3) {
        goto bw;
    }
    return 0;
}
