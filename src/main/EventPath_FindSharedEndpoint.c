#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u8 a, b, c, d; } E;
s32 EventPath_FindSharedEndpoint(u8 *o, E *x, E *y)
{
    u32 xc, xd, yc, yd;
    s32 i;
    E *e;
    o[0] = 0;
    o[1] = 0;
    xc = x[0].c;
    yc = y[0].c;
    xd = x[0].d;
    yd = y[0].d;
    if (xc == yc && xd == yd) return 1;
    i = 0;
    goto c1;
b1:
    e = &y[i];
    if (e->b == 0xff) {
        yc = e->c;
        yd = e->d;
        o[1] = i;
        goto d1;
    }
    i++;
c1:
    if (i < 0x10) goto b1;
d1:
    if (xc == yc && xd == yd) return 2;
    i = 0;
    goto c2;
b2:
    e = &x[i];
    if (e->b == 0xff) {
        xc = e->c;
        xd = e->d;
        o[0] = i;
        goto d2;
    }
    i++;
c2:
    if (i < 0x10) goto b2;
d2:
    if (xc == yc && xd == yd) return 3;
    yc = y[0].c;
    yd = y[0].d;
    o[1] = 0;
    if (xc == yc && xd == yd) return 4;
    return 0;
}
