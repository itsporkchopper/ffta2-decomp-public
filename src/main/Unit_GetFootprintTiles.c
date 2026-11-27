#include "types.h"
extern u32 Unit_GetBattleSlotProperty(void *a, s32 b);
extern s32 func_02065d94(void *a);
extern s32 func_02065fb4(void *a);
extern s32 func_02065ea8(void *a);
extern const s8 gUnitSixTileFootprintOffsets[];
extern const s8 gUnitNineTileFootprintOffsets[];
extern const s8 gUnitThreeTileFootprintOffsets[];

#pragma opt_strength_reduction off
s32 Unit_GetFootprintTiles(u8 *out, void *o, u32 x, u32 y)
{
    u32 i;
    const s8 *t;
    u8 *q;
    u32 i2, i3;
    const s8 *t2, *t3;
    u8 *q2, *q3;
    if (x == 0xff) x = (u8)Unit_GetBattleSlotProperty(o, 0x2e);
    if (y == 0xff) y = (u8)Unit_GetBattleSlotProperty(o, 0x2f);
    if (func_02065d94(o) != 0) {
        if (out != 0) {
            out[0] = x;
            out[1] = y;
            q = out + 2;
            t = gUnitSixTileFootprintOffsets;
            i = 0;
            goto c5;
        b5:
            q[0] = x + t[0];
            q[1] = y + t[1];
            t += 2;
            q += 2;
            i++;
        c5:
            if (i < 5) goto b5;
        }
        return 6;
    }
    if (func_02065fb4(o) != 0) {
        if (out != 0) {
            out[0] = x;
            out[1] = y;
            q2 = out + 2;
            t2 = gUnitNineTileFootprintOffsets;
            i2 = 0;
            goto c8;
        b8:
            q2[0] = x + t2[0];
            q2[1] = y + t2[1];
            t2 += 2;
            q2 += 2;
            i2++;
        c8:
            if (i2 < 8) goto b8;
        }
        return 9;
    }
    if (func_02065ea8(o) != 0) {
        if (out != 0) {
            out[0] = x;
            out[1] = y;
            q3 = out + 2;
            t3 = gUnitThreeTileFootprintOffsets;
            i3 = 0;
            goto c2;
        b2:
            q3[0] = x + t3[0];
            q3[1] = y + t3[1];
            t3 += 2;
            q3 += 2;
            i3++;
        c2:
            if (i3 < 2) goto b2;
        }
        return 3;
    }
    if (out != 0) {
        out[0] = x;
        out[1] = y;
    }
    return 1;
}
#pragma opt_strength_reduction reset
