#include "types.h"
#pragma opt_common_subs off
typedef struct { u8 p0[4]; u8 b4, b5; u8 p1[2]; u8 b8; u8 p2[0x1b]; u8 b24, b25; } G;
extern G *data_02131168;
extern s32 func_02011d18(s32 v);
s32 func_020c9378(u16 *a, u16 *b)
{
    G *g;
    s32 y;
    s32 d2;
    s32 cx;
    s32 cy;
    s32 bx;
    s32 n;
    s32 by;
    s32 d1;
    s8 ax;
    s32 x;
    s8 ay;
    x = *a;
    y = *b;
    g = data_02131168;
    n = g->b8;
    ax = x % n;
    ay = x / n;
    bx = (y % n) << 24;
    by = (y / n) << 24;
    if (ax == (bx >> 24) && ay == (by >> 24)) return 0;
    cy = g->b25;
    cx = g->b24;
    d1 = func_02011d18(cx - ax) + func_02011d18(cy - ay);
    d2 = func_02011d18(cx - (bx >> 24)) + func_02011d18(cy - (by >> 24));
    if (d1 < d2) return -1;
    if (d1 > d2) return 1;
    cy = g->b5;
    cx = g->b4;
    d1 = func_02011d18(cx - ax) + func_02011d18(cy - ay);
    d2 = func_02011d18(cx - (bx >> 24)) + func_02011d18(cy - (by >> 24));
    if (d1 < d2) return -1;
    return d1 > d2;
}
