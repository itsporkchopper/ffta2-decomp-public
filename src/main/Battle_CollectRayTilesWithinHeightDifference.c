#include "types.h"
extern void Map_GetTileDimensions(u8 *w, u8 *h);
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern s32 Map_GetTileInfo(void *buf, s32 x, s32 y);
extern s32 Map_GetTileHeightForMovementProfile(s32 h, void *buf);
extern s32 Unit_UsesThreeByThreeFootprint(s32 h);
extern BOOL Battle_IsTileInfoAllowedForCollection(void *buf);
extern s32 Map_GetSurfaceHeightAtWorldPosition(s32 x, s32 y);
extern s32 abs(s32 v);
extern s32 Unit_FootprintContainsTile(s32 h, s32 a, s32 b, s32 x, s32 y);
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_common_subs off
s32 Battle_CollectRayTilesWithinHeightDifference(u8 *out, s32 a, s32 x, s32 y, s8 dx, s8 dy, s32 range, s32 thr, s32 ang, u8 ua, u8 ub) {
    u32 cell[3];
    u8 sz[2];
    s32 i;
    s32 n = 0;
    s32 h;
    s32 px, py;
    s32 lrange;
    s32 lub, lua;
    s32 lthr;
    s32 ldy, ldx;
    s32 q;
    s32 lang;
    Map_GetTileDimensions(&sz[1], &sz[0]);
    h = Unit_GetBattleSlotProperty(a, 0x45);
    if (Map_GetTileInfo(cell, (u8)x, (u8)y) == 0) return n;
    lang = ang;
    if (lang < 0) lang = Map_GetTileHeightForMovementProfile(h, cell);
    q = Unit_UsesThreeByThreeFootprint(a);
    i = 1;
    ldx = dx; ldy = dy; lua = ua; lub = ub; lthr = thr; lrange = range;
    goto cond;
body:
    px = x + ldx * i;
    py = y + ldy * i;
    if (px < 0 || py < 0 || !(px < sz[1] && py < sz[0])) goto done;
    if (Map_GetTileInfo(cell, (u8)px, (u8)py) != 0) {
        if (Battle_IsTileInfoAllowedForCollection(cell) != 0) {
            if (abs(lang - Map_GetSurfaceHeightAtWorldPosition((s16)(px * 32 + 16), (s16)(py * 32 + 16))) <= lthr) {
                if (q == 0 || Unit_FootprintContainsTile(a, lua, lub, (u8)px, (u8)py) == 0) {
                    if (out != 0) {
                        out[n * 2] = px;
                        out[n * 2 + 1] = py;
                    }
                    n++;
                }
            }
        }
    }
    i++;
cond:
    if (i <= lrange) goto body;
done:
    return n;
}
