#include "types.h"
typedef struct { u8 pad0[8]; u8 f8; u8 pad9[0x1b]; u8 f24; u8 f25; } G;
extern G *data_02131168;
extern s32 func_02011d18(s32 v);
extern s32 func_020c08a0(u16 *a, u16 *b);
s32 func_020c07e0(u16 *a, u16 *b)
{
    G *g = data_02131168;
    s32 x = *a;
    s32 n = g->f8;
    s32 d1, d2;
    s32 y;
    s8 rx, qx;
    rx = x % n;
    qx = x / n;
    d1 = func_02011d18(rx - g->f24) + func_02011d18(qx - g->f25);
    y = *b;
    d2 = func_02011d18((s8)(y % n) - g->f24) + func_02011d18((s8)(y / n) - g->f25);
    if (d1 > d2) return -1;
    if (d1 < d2) return 1;
    return func_020c08a0(a, b);
}
