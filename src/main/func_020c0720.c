#include "types.h"
#pragma opt_propagation off
typedef struct { u8 pad0[8]; u8 f8; u8 pad9[0x1b]; u8 f24; u8 f25; } G;
extern G *data_02131168;
extern s32 func_02011d18(s32 v);
extern s32 func_020c08a0(u16 *a, u16 *b);
s32 func_020c0720(u16 *a, u16 *b)
{
    G *g;
    s32 x;
    s32 d1;
    s32 d2;
    s32 y;
    s8 rx;
    s8 qx;
    u8 cx;
    u8 cy;
    s32 n;
    g = data_02131168;
    x = *a;
    n = g->f8;
    rx = x % n;
    qx = x / n;
    cx = g->f24;
    cy = g->f25;
    y = *b;
    d1 = func_02011d18(rx - cx) + func_02011d18(qx - cy);
    d2 = func_02011d18((s8)(y % n) - cx) + func_02011d18((s8)(y / n) - cy);
    if (d1 < d2) return -1;
    if (d1 > d2) return 1;
    return func_020c08a0(a, b);
}
