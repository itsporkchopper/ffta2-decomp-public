#include "types.h"
extern void Map_GetTileDimensions(u8 *w, u8 *h);
extern s32 Battle_CollectThreeParallelRayTiles(u8 *out, s32 a, s32 x, s32 y, s8 tx, s8 ty, s32 e, s32 f, s32 w, s32 h);
extern s8 gBattleDirectionalSweepFirstXOffset[];
extern s8 gBattleDirectionalSweepOffsetTail[];
#pragma opt_strength_reduction off
s32 Battle_CollectFourDirectionalWideRayTiles(u8 *out, s32 a, s32 x, s32 y, s32 e, s32 f) {
    u8 sz[2];
    s32 n;
    u32 i;
    s32 sy;
    s32 sx;
    s32 dx;
    s32 dy;
    s32 tx;
    s32 ty;
    Map_GetTileDimensions(&sz[1], &sz[0]);
    sx = (s8)x;
    n = 0;
    sy = (s8)y;
    i = 0;
    goto cond;
body:
    dx = gBattleDirectionalSweepFirstXOffset[i * 2];
    dy = gBattleDirectionalSweepOffsetTail[i * 2];
    tx = x + dx;
    ty = y + dy;
    n += Battle_CollectThreeParallelRayTiles(out == 0 ? 0 : out + n * 2, a, sx, sy, tx, ty, e, f, sz[1], sz[0]);
    i++;
cond:
    if (i < 4) goto body;
    return n;
}
