#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma opt_propagation off


void Auction_BlendPackedColors(u16 *a, u16 *b, u16 *dst, u32 w, int n)
{
    int i;
    u16 pa, pb;
    u32 c;
    u32 hi;
    u32 iw;
    int m;
    iw = 0x100 - w;
    i = 0;
    m = n;
    goto test;
body:
    pb = *b++;
    pa = *a++;
    i++;
    {
        u32 x = pa & 0x1f;
        u32 y = pb & 0x1f;
        c = (x * iw + y * w) >> 8;
    }
    hi = pb & 0x8000;
    if (c > 0x1f) c = 0x1f;
    pa >>= 5;
    pb >>= 5;
    hi |= c;
    {
        u32 x = pa & 0x1f;
        u32 y = pb & 0x1f;
        c = (x * iw + y * w) >> 8;
    }
    if (c > 0x1f) c = 0x1f;
    hi |= c << 5;
    {
        u32 x = ((u32)pa >> 5) & 0x1f;
        u32 y = ((u32)pb >> 5) & 0x1f;
        c = (x * iw + y * w) >> 8;
    }
    if (c > 0x1f) c = 0x1f;
    *dst++ = hi | (c << 10);
test:
    if (i < m / 2) goto body;
}
