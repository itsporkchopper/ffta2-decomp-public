#include "types.h"
extern s32 abs(s32 a);
extern s32 UnitList_CollectUnits(s32 a, s32 b, s32 *c, s32 d);
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern s32 Unit_TestFlagSafe(s32 a, s32 b);
extern s32 func_02062228(s32 a, s32 b);
extern s32 Unit_GetFootprintTiles(u8 *buf, s32 t, s32 a, s32 b);
extern s32 Battle_AreTilesWithinOneStepAndHeightLimit(s32 a, s32 x, s32 y, s32 bx, s32 by);
extern s32 Dir_CompareDeltaDirections(s8 *a, s8 *b);
extern void MATH_QSort(u8 *base, s32 n, s32 size, void *cmp, s32 z);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 Battle_CollectUnitFootprintTargetTiles(u8 *out, s32 ptr, s32 x, s32 y, u16 mode)
{
    s32 arr[12];
    u8 buf[18];
    volatile u8 tmp1, tmp0;
    u8 *o1;
    u8 c0, c1, d0, d1;
    s32 a1, a2;
    s32 n, count, flag, idx, found, r8, t, m, j, i, k;
    u8 *q;
    n = UnitList_CollectUnits(5, 0, arr, 12);
    flag = count = 0;
    switch (mode) {
    case 5: case 6: case 7: case 8: case 9: case 10:
        if (out != 0) {
            out[0] = x;
            out[1] = y;
        }
        count++;
        flag = 1;
    case 1: case 2: case 3: case 4:
        r8 = Unit_GetBattleSlotProperty(ptr, 0x45);
        idx = 0;
        goto c1;
    b1:
        t = arr[idx];
        if (Unit_TestFlagSafe(t, 2) != 0) goto n1;
        if (flag != 0) {
            if (func_02062228(ptr, t) != 0) goto n1;
        } else {
            if (func_02062228(ptr, t) == 0) goto n1;
        }
        a1 = Unit_GetBattleSlotProperty(t, 0x2e) & 0xff;
        a2 = Unit_GetBattleSlotProperty(t, 0x2f) & 0xff;
        found = 0;
        m = Unit_GetFootprintTiles(buf, t, a1, a2);
        j = 0;
        goto c2;
    b2:
        q = &buf[j * 2];
        if (Battle_AreTilesWithinOneStepAndHeightLimit(r8, x, y, q[0], q[1]) != 0) {
            found = 1;
            goto e2;
        }
        j++;
    c2:
        if (j < m) goto b2;
    e2:
        if (found == 0) goto n1;
        if (out != 0) {
            out[count * 2] = q[0];
            out[count * 2 + 1] = q[1];
        }
        count++;
    n1:
        idx++;
    c1:
        if (idx < n) goto b1;
    }
    if (out != 0 && count != 0) {
        r8 = 0;
        goto c3;
    b3:
        o1 = out + 1;
        out[r8 * 2] -= x;
        o1[r8 * 2] -= y;
        r8++;
    c3:
        if (r8 < count) goto b3;
        if (mode == 2) {
            r8 = 1;
            goto c4;
        b4:
            if (abs(((s8 *)out)[0] + ((s8 *)out)[r8 * 2]) + abs(((s8 *)out)[1] + ((s8 *)(out + r8 * 2))[1]) == 0) {
                r8 = (r8 == 1) ? 2 : 1;
                q = &out[r8 * 2];
                c0 = q[0];
                c1 = q[1];
                d0 = out[0];
                d1 = out[1];
                tmp0 = c0;
                tmp1 = c1;
                out[r8 * 2] = d0;
                q[1] = d1;
                out[0] = c0;
                out[1] = c1;
                goto e4;
            }
            r8++;
        c4:
            if (r8 < count) goto b4;
            r8 = r8;
        e4:;
        } else {
            MATH_QSort(out, count, 2, Dir_CompareDeltaDirections, 0);
        }
        r8 = 0;
        goto c5;
    b5:
        o1 = out + 1;
        out[r8 * 2] += x;
        o1[r8 * 2] += y;
        r8++;
    c5:
        if (r8 < count) goto b5;
    }
    return count;
}
