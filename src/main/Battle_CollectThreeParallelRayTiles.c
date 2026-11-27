#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern s32 Map_GetTileInfo(void *buf, u8 x, u8 y);
extern s32 abs(s32 v);
extern s32 Map_GetTileHeightForMovementProfile(s32 h, void *buf);
extern s32 Battle_CollectRayTilesWithinHeightDifference(u8 *out, s32 a, s32 x, s32 y, s32 dx, s32 dy, s32 range, s32 thr, s32 ang, u8 ua, u8 ub);
s32 Battle_CollectThreeParallelRayTiles(u8 *out, s32 a, s32 x, s32 y, s8 tx, s8 ty, s32 e, s32 f) {
    s32 dx;
    s32 dy;
    s32 b;
    s32 t;
    s32 yy;
    s32 n;
    u32 cell[3];
    s32 h;
    u8 uy;
    u8 ux;
    s64 q;
    q = (s32)out;
    b = (s32)q;
    q = y;
    yy = (s32)q;
    n = 0;
    h = Unit_GetBattleSlotProperty(a, 0x45);
    uy = (u8)yy;
    ux = (u8)x;
    if (Map_GetTileInfo(cell, ux, uy) == 0) return n;
    dx = (s8)((u32)tx - (u32)x);
    dy = (s8)((u32)ty - (u32)yy);
    t = abs(dx);
    if (t < abs(dy)) dx = 0;
    else dy = 0;
    if (dx != 0) dx = (s8)(dx / abs(dx));
    if (dy != 0) dy = (s8)(dy / abs(dy));
    t = (s32)((u32)x + (u32)dx);
    yy = (s32)((u32)yy + (u32)dy);
    x = Map_GetTileHeightForMovementProfile(h, cell);
    n += (u32)Battle_CollectRayTilesWithinHeightDifference(b == 0 ? 0 : (u8 *)b, a, (s8)t, (s8)yy, dx, dy, e, f, x, ux, uy);
    n += (u32)Battle_CollectRayTilesWithinHeightDifference(b == 0 ? 0 : (u8 *)((u32)b + (u32)n * 2u), a, (s8)((u32)t + (u32)dy), (s8)((u32)yy + (u32)dx), dx, dy, e, f, x, ux, uy);
    return n + (u32)Battle_CollectRayTilesWithinHeightDifference(b == 0 ? 0 : (u8 *)((u32)b + (u32)n * 2u), a, (s8)((u32)t - (u32)dy), (s8)((u32)yy - (u32)dx), dx, dy, e, f, x, ux, uy);
}
