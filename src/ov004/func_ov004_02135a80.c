#include "types.h"
#pragma opt_loop_invariants off


void func_ov004_02135a80(u16 *a, u16 *b, u16 *dst, u32 w, int n)
{
    u32 iw = 0x100 - w;
    int i = 0;
    goto test;
body:
    {
        u16 pb = *b++;
        u16 pa = *a++;
        s32 r;
        u32 g, bl;
        u32 hi;
        i++;
        r = ((pa & 0x1f) * iw + (pb & 0x1f) * w) >> 8;
        pa >>= 5;
        hi = pb & 0x8000;
        pb >>= 5;
        if (r > 0x1f) r = 0x1f;
        hi |= r;
        g = ((pa & 0x1f) * iw + (pb & 0x1f) * w) >> 8;
        pa >>= 5;
        pb >>= 5;
        if (g > 0x1f) g = 0x1f;
        bl = ((pa & 0x1f) * iw + (pb & 0x1f) * w) >> 8;
        hi |= g << 5;
        if (bl > 0x1f) bl = 0x1f;
        *(volatile u16 *)dst++ = hi | (bl << 10);
    }
test:
    if (i < n / 2) goto body;
}
