#include "types.h"
extern s32 UnitList_CollectUnits(s32 a, s32 b, u32 *c, s32 d);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern void Map_GetTileDimensions(u8 *a, u8 *b);
static inline BOOL bit(u32 o)
{
    return (Unit_GetProperty(o, 8) & 1) != 0;
}
#pragma opt_lifetimes off
#pragma opt_propagation off
BOOL Battle_GetFilteredUnitTileCentroid(s32 flag, u8 *outx, u8 *outy)
{
    u32 list[12];
    u8 pr[2];
    u32 o;
    s32 n;
    s32 i;
    s32 sx;
    s32 sy;
    s32 cnt;
    s32 qx, qy;
    n = UnitList_CollectUnits(5, 0, list, 12);
    sy = 0;
    cnt = i = sx = sy;
    goto cond;
body:
    o = list[i];
    if (flag != 0) {
        if (!bit(o)) goto next;
    } else {
        if (bit(o)) goto next;
    }
    sx += Unit_GetBattleSlotProperty(o, 0x2e);
    sy += Unit_GetBattleSlotProperty(o, 0x2f);
    cnt++;
next:
    i++;
cond:
    if (i < n) goto body;
    if (cnt == 0) {
        Map_GetTileDimensions(&pr[1], &pr[0]);
        *outx = pr[1] >> 1;
        *outy = pr[0] >> 1;
        return 1;
    }
    qy = sx / cnt;
    qx = sy / cnt;
    *outx = qy;
    *outy = qx;
    return 1;
}
