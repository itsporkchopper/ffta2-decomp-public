#include "types.h"
extern void Map_GetTileDimensions(u8 *w, u8 *h);
extern s32 Map_GetTileInfo(void *buf, s32 x, s32 y);
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern s32 Map_GetTileHeightForMovementProfile(s32 h, void *buf);
extern s32 Dir_FromDelta(s32 a, s32 b);
extern BOOL Battle_TestAndStoreHeightLimitedTile(u8 *out, s32 x, s32 y, s32 w, s32 h, s32 thr, s32 ang);
extern s8 *gBattleDirectionalTileOffsetTables[];
#pragma opt_strength_reduction off
s32 Battle_CollectDirectionalOffsetTiles(u8 *out, s32 a, s32 x, s32 y, s8 ax, s8 ay, s32 thr) {
    u32 cell[3];
    u8 sz[2];
    s32 ang;
    u32 i;
    s32 n;
    s8 *tab;
    s32 dx, dy;
    s32 k;
    s8 *p;
    if (Map_GetTileInfo(cell, x, y) == 0) return 0;
    ang = Map_GetTileHeightForMovementProfile(Unit_GetBattleSlotProperty(a, 0x45), cell);
    tab = gBattleDirectionalTileOffsetTables[Dir_FromDelta((s8)(ax - x), (s8)(ay - y))];
    Map_GetTileDimensions(&sz[1], &sz[0]);
    n = 0;
    i = 0;
    goto cond;
body:
    k = i << 1;
    dx = tab[k];
    dy = (tab + i * 2)[1];
    if (Battle_TestAndStoreHeightLimitedTile(out == 0 ? 0 : out + n * 2, x + dx, y + dy, sz[1], sz[0], thr, ang) != 0) n++;
    i++;
cond:
    if (i < 4) goto body;
    return n;
}
