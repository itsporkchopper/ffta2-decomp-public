#include "types.h"
#pragma opt_propagation off
typedef struct { u8 pad0[8]; u8 f8; u8 pad9[0x1b]; u8 f24; u8 f25; } G;
extern G *gBattleCurrentUnitAiRuntime;
extern s32 abs(s32 v);
extern s32 Array_CompareGridIndicesByRandomKey(u16 *a, u16 *b);
s32 Array_CompareGridIndicesByDistanceDescending(u16 *a, u16 *b)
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
    g = gBattleCurrentUnitAiRuntime;
    x = *a;
    n = g->f8;
    rx = x % n;
    qx = x / n;
    cx = g->f24;
    cy = g->f25;
    y = *b;
    d1 = abs(rx - cx) + abs(qx - cy);
    d2 = abs((s8)(y % n) - cx) + abs((s8)(y / n) - cy);
    if (d1 > d2) return -1;
    if (d1 < d2) return 1;
    return Array_CompareGridIndicesByRandomKey(a, b);
}
