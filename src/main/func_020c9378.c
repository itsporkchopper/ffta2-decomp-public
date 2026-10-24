#include "types.h"
typedef struct { u8 p0[4]; u8 b4, b5; u8 p1[2]; u8 b8; u8 p2[0x1b]; u8 b24, b25; } G;
extern G *data_02131168;
extern s32 func_02011d18(s32 v);
s32 func_020c9378(u16 *a, u16 *b)
{
    s32 pa;
    s32 pb;
    s32 w;
    s8 bx;
    s8 by;
    s8 ay;
    s32 cy;
    s32 db;
    s32 cx;
    G *g;
    s32 da;
    s8 ax;
    pa = *a;
    g = data_02131168;
    w = g->b8;
    pb = *b;
    ax = pa % w;
    ay = pa / w;
    by = pb / w;
    bx = pb % w;
    if (ax == bx && ay == by) return 0;
    cy = g->b25;
    cx = g->b24;
    da = func_02011d18(cx - ax);
    da += func_02011d18(cy - ay);
    db = func_02011d18(cx - bx);
    db += func_02011d18(cy - by);
    if (da < db) return -1;
    if (da > db) return 1;
    cy = g->b5;
    cx = g->b4;
    da = func_02011d18(cx - ax);
    da += func_02011d18(cy - ay);
    db = func_02011d18(cx - bx);
    db += func_02011d18(cy - by);
    if (da < db) return -1;
    return da > db;
}
