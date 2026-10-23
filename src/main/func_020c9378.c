#include "types.h"
typedef struct { u8 p0[4]; u8 b4, b5; u8 p1[2]; u8 b8; u8 p2[0x1b]; u8 b24, b25; } G;
extern G *data_02131168;
extern s32 func_02011d18(s32 v);
s32 func_020c9378(u16 *a, u16 *b)
{
    s8 ay;
    u32 pb = *b;
    s32 cy;
    s32 da;
    G *g = data_02131168;
    s8 by;
    s32 cx;
    u32 pa = *a;
    s8 bx;
    s32 db;
    u32 w = g->b8;
    s8 ax;
    ax = pa % w;
    ay = pa / w;
    bx = pb % w;
    by = pb / w;
    if (ax == bx && ay == by) return 0;
    cx = g->b24;
    cy = g->b25;
    da = func_02011d18(cx - ax);
    da += func_02011d18(cy - ay);
    db = func_02011d18(cx - bx);
    db += func_02011d18(cy - by);
    if (da < db) return -1;
    if (da > db) return 1;
    cx = g->b4;
    cy = g->b5;
    da = func_02011d18(cx - ax);
    da += func_02011d18(cy - ay);
    db = func_02011d18(cx - bx);
    db += func_02011d18(cy - by);
    if (da < db) return -1;
    return da > db;
}
