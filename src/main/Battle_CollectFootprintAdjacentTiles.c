#include "types.h"
extern s32 Unit_UsesThreeByThreeFootprint(s32 a);
extern s32 Battle_CollectFilteredDiamondTiles(u8 *out, s32 a, s32 m, s32 thr, s32 x, s32 y, s32 p, s32 q);
extern void Map_GetTileDimensions(u8 *w, u8 *h);
extern s32 Map_GetTileInfo(void *buf, s32 x, s32 y);
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern s32 Map_GetTileHeightForMovementProfile(s32 h, void *buf);
extern BOOL Battle_TestAndStoreHeightLimitedTile(u8 *out, s32 x, s32 y, s32 w, s32 h, s32 thr, s32 ang);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 Battle_CollectFootprintAdjacentTiles(u8 *out, s32 a, s32 x, s32 y, s32 thr) {
    u32 cell[3];
    u8 sz[2];
    s32 i;
    s32 n;
    s32 ang;
    s32 z;
    s32 t;
    s32 t2;
    if (Unit_UsesThreeByThreeFootprint(a) == 0) {
        return Battle_CollectFilteredDiamondTiles(out, a, 1, thr, x, y, 0, 0);
    }
    Map_GetTileDimensions(&sz[1], &sz[0]);
    if (Map_GetTileInfo(cell, x, y) == 0) return 0;
    ang = Map_GetTileHeightForMovementProfile(Unit_GetBattleSlotProperty(a, 0x45), cell);
    z = n = 0;
    i = -1;
    goto c1;
b1:
    if (Battle_TestAndStoreHeightLimitedTile(out == 0 ? z : out + n * 2, x + i, y + 2, sz[1], sz[0], thr, ang) != 0) n++;
    i++;
c1:
    if (i < 2) goto b1;
    i = -1;
    goto c2;
b2:
    t = y - i;
    if (Battle_TestAndStoreHeightLimitedTile(out == 0 ? 0 : out + n * 2, x + 2, t, sz[1], sz[0], thr, ang) != 0) n++;
    i++;
c2:
    if (i < 2) goto b2;
    i = -1;
    goto c3;
b3:
    t = y - 2;
    t2 = x - i;
    if (Battle_TestAndStoreHeightLimitedTile(out == 0 ? 0 : out + n * 2, t2, t, sz[1], sz[0], thr, ang) != 0) n++;
    i++;
c3:
    if (i < 2) goto b3;
    i = -1;
    goto c4;
b4:
    t2 = x - 2;
    t = y - i;
    if (Battle_TestAndStoreHeightLimitedTile(out == 0 ? 0 : out + n * 2, t2, t, sz[1], sz[0], thr, ang) != 0) n++;
    i++;
c4:
    if (i < 2) goto b4;
    return n;
}
