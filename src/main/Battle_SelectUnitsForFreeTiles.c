#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
extern s32 Unit_FindAtTile(u32 a, u32 b);
extern u32 Map_GetMaskedTileFlags(u32 a, u32 b);
extern u32 Unit_GetBattleSlotProperty(u32 o, s32 k);
extern void MATH_QSort(u32 *list, s32 n, s32 sz, void *cmp, s32 z);
extern s32 Unit_IsTileTraversable(u32 o, s32 a, s32 b);
extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern s32 Battle_CompareUnitsByMovementModeThreeThenFour(u32 *a, u32 *b);
extern s32 Battle_CompareUnitsByMovementModeTwoThenThreeThenFour(u32 *a, u32 *b);
extern s32 Battle_CompareUnitsForDefaultFreeTilePlacement(u32 *a, u32 *b);
s32 Battle_SelectUnitsForFreeTiles(u32 *list, s32 n, u8 *pairs, s32 cnt)
{
    u32 out[12];
    u8 *p;
    s32 i;
    s32 j;
    u32 t;
    s32 w;
    u32 f;
    if (cnt == 0) return 0;
    if (n == 0) return 0;
    w = 0;
    i = 0;
    goto cond;
body:
    p = pairs + i * 2;
    if (Unit_FindAtTile(p[0], p[1]) != 0) goto next;
    f = Map_GetMaskedTileFlags(p[0], p[1]);
    if (f & 0x200) {
        j = 0;
        goto c2;
b2:
        t = list[j];
        if (t != 0) {
            if (((u8 *)Unit_GetBattleSlotProperty(t, 0x45))[1] == 4) {
                out[w++] = t;
                list[j] = 0;
                goto next;
            }
        }
        j++;
c2:
        if (j < n) goto b2;
        i = i;
        goto next;
    }
    if (f & 0x10) {
        MATH_QSort(list, n, 4, Battle_CompareUnitsByMovementModeThreeThenFour, 0);
        t = list[0];
        if (t == 0) goto end;
        if (Unit_IsTileTraversable(t, (s8)p[0], (s8)p[1]) == 0) goto next;
        out[w++] = t;
        list[0] = 0;
    } else if (f & 0x2) {
        MATH_QSort(list, n, 4, Battle_CompareUnitsByMovementModeTwoThenThreeThenFour, 0);
        t = list[0];
        if (t == 0) goto end;
        if (Unit_IsTileTraversable(t, (s8)p[0], (s8)p[1]) == 0) goto next;
        out[w++] = t;
        list[0] = 0;
    } else {
        MATH_QSort(list, n, 4, Battle_CompareUnitsForDefaultFreeTilePlacement, 0);
        t = list[0];
        if (t == 0) goto end;
        if (Unit_IsTileTraversable(t, (s8)p[0], (s8)p[1]) == 0) goto next;
        out[w++] = t;
        list[0] = 0;
    }
next:
    i++;
cond:
    if (i < cnt) goto body;
end:
    if (w != 0) MI_CpuCopy8(out, list, w * 4);
    return w;
}
