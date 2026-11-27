#include "types.h"
extern u32 Unit_GetBattleSlotProperty(u32 id, u32 k);
extern u32 Array_SortGridIndicesByMode(void *o, s32 k, u32 n);
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *p, u32 id);
extern u32 Array_GetSortedGridCoordinates(void *o, s32 i, u8 *r, u8 *q);
extern u32 Battle_IsActorTileAllowedBySearchAndObjects(u8 *h, u32 a, u32 b, u32 c);
extern u32 Battle_FindUnitReachableDestinationTowardTile(void *o, u32 a, u32 b, u8 *c, u8 *d);
s32 Battle_FindReachableSortedGridDestination(u32 *o, s32 k, s32 lim, u8 *out)
{
    u8 *h;
    u32 lm;
    s32 n;
    s32 i;
    u32 x0;
    u32 y0;
    u8 a, b, c, d;
    x0 = Unit_GetBattleSlotProperty(o[0], 0x2e) & 0xff;
    y0 = Unit_GetBattleSlotProperty(o[0], 0x2f) & 0xff;
    n = Array_SortGridIndicesByMode(o, k, 1);
    lm = Unit_GetBattleSlotProperty(o[0], 0x34) & 0xff;
    if (lim < 0) lm = 0xff;
    else if ((s32)lm > lim) lm = lim & 0xff;
    h = Battle_GetContext();
    h = UnitActor_FindByUnit(h + 0x1b8 + 0x9c00, o[0]);
    i = 0;
    goto cd;
bd:
    if (Array_GetSortedGridCoordinates(o, i, &a, &b) == 0) goto nx;
    if (lim >= 0) {
        if (Battle_IsActorTileAllowedBySearchAndObjects(h, a, b, lm) == 0) goto nx;
        if (x0 == a && y0 == b) return 0;
        out[0] = a;
        out[1] = b;
        return 1;
    } else {
        if (Battle_FindUnitReachableDestinationTowardTile(o, a, b, &c, &d) == 0) goto nx;
        if (x0 == c && y0 == d) return 0;
        out[0] = c;
        out[1] = d;
        return 1;
    }
nx:
    i++;
cd:
    if (i < n) goto bd;
    return 0;
}
