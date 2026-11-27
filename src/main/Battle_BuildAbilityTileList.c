#include "types.h"
typedef struct { u8 p0[0xb]; u8 b0b; u8 b0c; u8 b0d; u8 b0e; u8 p1[0x11]; u32 f0:1; u32 f1:1; u32 f2:30; } S;
typedef struct { u8 p0[5]; u8 b5; } S2;
extern S *AbilityData_GetRecord(s32 b);
extern S2 *ItemData_GetRecord(s32 a);
extern s32 Ability_UsesAdjacentDiamondTargeting(s32 b);
extern s32 Ability_UsesMapObjectPlacementTargeting(s32 b);
extern s32 Ability_GetDiamondAreaRadiusAndCenterPolicy(s32 b, s32 *p);
extern s32 Battle_CollectFilteredDiamondTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 Battle_CollectCrossTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d);
extern s32 Battle_CollectBidirectionalLineTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 Battle_CollectRayTilesWithinHeightDifference(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern s32 Battle_CollectFootprintAdjacentTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c);
extern s32 Battle_CollectFilteredUnitPositions(u8 *out, s32 ptr, s32 a, s32 b, s32 c);
extern s32 Battle_CollectAllDirectionalOffsetTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c);
extern s32 Battle_CollectDirectionalOffsetTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d, s32 e);
extern s32 ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(s32 a);
extern s32 Battle_HasWeaponAttackAreaExpansion(s32 ptr, s32 b, s32 a);
extern s32 Battle_CollectCardinalHeightLimitedRayTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d);
extern s32 Battle_CollectHeightLimitedRayTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 Battle_CollectFourDirectionalWideRayTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d);
extern void Map_GetTileDimensions(u8 *a, u8 *b);
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern s32 Unit_GetProperty(s32 a, s32 b);
extern void Dir_GetDelta(s32 d, s8 *x, s8 *y);
extern s32 Battle_CollectThreeParallelRayTiles(u8 *out, s32 ptr, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern s32 UnitList_CollectUnits(s32 a, s32 b, s32 *c, s32 d);
extern s32 Unit_IsType8A(s32 a);
extern s32 SaveData_GetFlag(s32 a);
extern s32 EventScript_ResolvePlacementTemplateIndex(s32 a);
extern s32 Battle_ReadAndValidatePlacementTile(s32 a, u8 *b, u8 *c);
extern s32 abs(s32 a);
extern s32 _s32_div_f(s32 a, s32 b);
extern u8 gDirFirstPositionGroupFlagId[];
extern u8 gDirFirstPositionGroupPrimaryX[][16];
extern u8 gDirFirstPositionGroupPrimaryY[][16];
extern u8 gDirFirstPositionGroupFirstAlternateX[][16];
extern const u8 gDirConfiguredPositionGroupRecordTailStorage[][16];
#define PR(o, k) (((u8 (*)[2])(o))[k])
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 Battle_BuildAbilityTileList(u8 *out, s32 ptr, u16 pA, u16 pB, u32 flags, u8 a5, s32 a6, s8 a7, s32 a8)
{
    u8 v39, v38, v37, v36, v35, v34, v33, v32, v31, v30;
    s32 arr[12];
    s32 loc;
    u32 m;
    s32 sw, fl, n, i, cnt, j, dx, dy, t, v;
    S *s;
    S2 *s2;
    s32 i12;
    u8 *pp;
    u8 u8o, u8p;
    s32 t11;
    s32 i18, cnt18;
    m = flags & 0xf;
    if (m > 1) return 0;
    s = AbilityData_GetRecord(pB);
    fl = s->f1;
    sw = s->b0b;
    if (flags & 0x20) fl = 1;
    if (Ability_UsesAdjacentDiamondTargeting(pB) != 0) {
        pA = 0;
        sw = 7;
    }
    switch (sw) {
    case 8:
        a7 = (s8)a5;
        a8 = (s8)a6;
        m = 1;
    case 0:
        if (m == 0) {
            t = s->b0c;
            if (t == 0) t = 1;
            return Battle_CollectFilteredDiamondTiles(out, ptr, t, 0xff0, a5, a6, fl, Ability_UsesMapObjectPlacementTargeting(pB));
        } else {
            a6 = Ability_GetDiamondAreaRadiusAndCenterPolicy(pB, &loc);
            return Battle_CollectFilteredDiamondTiles(out, 0, loc, s->b0e << 4, (u8)a7, (u8)a8, a6, Ability_UsesMapObjectPlacementTargeting(pB));
        }
    case 1:
        if (m == 0) {
            return Battle_CollectCrossTiles(out, ptr, a5, a6, 0xff, s->b0e << 4);
        }
        dy = a8 - a6;
        dx = a7 - a5;
        if (dx != 0 && dy != 0) goto z1;
        if (dx == 0 && dy == 0) {
        z1:
            return 0;
        }
        if (dx != 0) dx = _s32_div_f(dx, abs(dx));
        if (dy != 0) dy = _s32_div_f(dy, abs(dy));
        return Battle_CollectBidirectionalLineTiles(out, ptr, a5, a6, (s8)(u8)dx, (s8)(u8)dy, 0xff, s->b0e << 4);
    case 2:
        if (m == 0) {
            return Battle_CollectCrossTiles(out, ptr, a5, a6, 0xff, s->b0e << 4);
        }
        dx = a7 - a5;
        dy = a8 - a6;
        if (dx != 0) dx = _s32_div_f(dx, abs(dx));
        if (dy != 0) dy = _s32_div_f(dy, abs(dy));
        return Battle_CollectRayTilesWithinHeightDifference(out, ptr, (s8)a5, (s8)a6, (s8)(u8)dx, (s8)(u8)dy, s->b0c, s->b0e << 4, -1, a5, a6);
    case 4:
        return Battle_CollectFootprintAdjacentTiles(out, ptr, a5, a6, s->b0e << 4);
    case 5:
        if (m == 0) {
            return Battle_CollectFilteredDiamondTiles(out, ptr, 0xc8, 0xff0, a5, a6, 1, 0);
        }
        return Battle_CollectFilteredUnitPositions(out, ptr, a5, a6, fl);
    case 6:
        if (m == 0) {
            return Battle_CollectAllDirectionalOffsetTiles(out, ptr, a5, a6, s->b0e << 4);
        }
        return Battle_CollectDirectionalOffsetTiles(out, ptr, a5, a6, a7, a8, s->b0e << 4);
    case 7:
        s2 = ItemData_GetRecord(pA);
        if (m == 0) {
            if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(pA) != 0) {
                if (fl != 0 || Battle_HasWeaponAttackAreaExpansion(ptr, pB, pA) != 0) v = 1;
                else v = 0;
                return Battle_CollectFilteredDiamondTiles(out, ptr, s2->b5, 0xff0, a5, a6, v, 0);
            }
            t = (flags & 0x10) ? 1 : 0;
            return Battle_CollectCardinalHeightLimitedRayTiles(out, ptr, a5, a6, s2->b5, t);
        }
        if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(pA) != 0) {
            if (Battle_HasWeaponAttackAreaExpansion(ptr, pB, pA) != 0) {
                return Battle_CollectFilteredDiamondTiles(out, 0, 1, 0x30, (u8)a7, (u8)a8, 1, 0);
            }
            return Battle_CollectFilteredDiamondTiles(out, 0, 0, 0xff0, (u8)a7, (u8)a8, 1, 0);
        }
        ptr = Unit_GetBattleSlotProperty(ptr, 0x45);
        dx = a7 - a5;
        dy = a8 - a6;
        if (dx != 0) dx = _s32_div_f(dx, abs(dx));
        if (dy != 0) dy = _s32_div_f(dy, abs(dy));
        m = (flags & 0x10) ? 1 : 0;
        return Battle_CollectHeightLimitedRayTiles(out, ptr, a5, a6, (s8)dx, (s8)dy, s2->b5, m);
    case 9:
        if (m == 0) {
            return Battle_CollectFourDirectionalWideRayTiles(out, ptr, a5, a6, 0xff, s->b0e << 4);
        }
        Map_GetTileDimensions(&v39, &v38);
        v = Unit_GetBattleSlotProperty(ptr, 0x30) & 0xff;
        switch (v) {
        case 1: v = 0; break;
        case 3: v = 2; break;
        }
        Dir_GetDelta(v, (s8 *)&v37, (s8 *)&v36);
        return Battle_CollectThreeParallelRayTiles(out, ptr, (s8)a5, (s8)a6, (s8)(a5 + (s8)v37), (s8)(a6 + (s8)v36), 0xff, s->b0e << 4, v39, v38);
    case 11:
        i = cnt = 0;
        goto c11;
    b11:
        if (SaveData_GetFlag(*(u16 *)(gDirFirstPositionGroupFlagId + i * 16)) != 0) {
            j = 0;
            goto d11;
        e11:
            t11 = gDirFirstPositionGroupFirstAlternateX[i][j * 2];
            if (t11 == 0xff) goto n11;
            if (out != 0) {
                PR(out, cnt)[0] = t11;
                PR(out, cnt)[1] = gDirConfiguredPositionGroupRecordTailStorage[i][j * 2];
            }
            cnt++;
            j++;
        d11:
            if ((u32)j < 6) goto e11;
        }
    n11:
        i++;
    c11:
        if ((u32)i < 7) goto b11;
        return cnt;
    case 12:
        n = UnitList_CollectUnits(5, 0, arr, 12);
        cnt = 0;
        pp = out;
        a6 = (s32)arr;
        i12 = 0;
        goto c12;
    b12:
        if (Unit_IsType8A(((s32 *)a6)[i12]) != 0) {
            if (m == 0) {
                if (out != 0) {
                    pp[0] = Unit_GetBattleSlotProperty(((s32 *)a6)[i12], 0x2e);
                    pp[1] = Unit_GetBattleSlotProperty(((s32 *)a6)[i12], 0x2f);
                    pp += 2;
                }
                cnt++;
            } else {
                if (a7 == (Unit_GetBattleSlotProperty(((s32 *)a6)[i12], 0x2e) & 0xff)) {
                    if (a8 == (Unit_GetBattleSlotProperty(((s32 *)a6)[i12], 0x2f) & 0xff)) {
                        if (out != 0) {
                            pp[0] = a7;
                            pp[1] = a8;
                        }
                        cnt++;
                        goto e12;
                    }
                }
            }
        }
        i12++;
    c12:
        if (i12 < n) goto b12;
    e12:
        return cnt;
    case 18:
        cnt18 = 0;
        i18 = 0;
        goto c18;
    b18:
        if (SaveData_GetFlag(*(u16 *)(gDirFirstPositionGroupFlagId + i18 * 16)) == 0) {
            if (out != 0) {
                u8o = gDirFirstPositionGroupPrimaryX[i18][0];
                u8p = gDirFirstPositionGroupPrimaryY[i18][0];
                PR(out, cnt18)[0] = u8o;
                PR(out, cnt18)[1] = u8p;
            }
            cnt18++;
        }
        i18++;
    c18:
        if ((u32)i18 < 7) goto b18;
        return cnt18;
    case 13:
    case 14:
        return Battle_CollectFootprintAdjacentTiles(out, ptr, a5, a6, s->b0e << 4);
    case 15:
        return Battle_CollectFilteredDiamondTiles(out, ptr, 4, s->b0e << 4, a5, a6, fl, 0);
    case 10:
    case 16:
    case 17:
        if (m == 0) {
            return Battle_CollectFourDirectionalWideRayTiles(out, ptr, a5, a6, s->b0d, s->b0e << 4);
        }
        Map_GetTileDimensions(&v35, &v34);
        t = Unit_GetBattleSlotProperty(ptr, 0x30) & 0xff;
        if (Unit_GetProperty(ptr, 6) == 0x85) t = 2;
        switch (t) {
        case 1: t = 0; break;
        case 3: t = 2; break;
        }
        Dir_GetDelta(t, (s8 *)&v33, (s8 *)&v32);
        return Battle_CollectThreeParallelRayTiles(out, ptr, (s8)a5, (s8)a6, (s8)(a5 + (s8)v33), (s8)(a6 + (s8)v32), s->b0d, s->b0e << 4, v35, v34);
    case 19:
        if (EventScript_ResolvePlacementTemplateIndex(0x7f) == 0xff) return 0;
        cnt = 0;
        i = 4;
        goto c19;
    b19:
        if (Battle_ReadAndValidatePlacementTile(i, &v31, &v30) != 0) {
            if (m == 0) {
                if (out != 0) {
                    PR(out, cnt)[0] = v31;
                    PR(out, cnt)[1] = v30;
                }
                cnt++;
            } else {
                if (a5 == v31 && a6 == v30) goto n19;
                if (v31 == a7 && v30 == a8) {
                    if (out != 0) {
                        PR(out, cnt)[0] = a7;
                        PR(out, cnt)[1] = a8;
                    }
                    cnt++;
                    goto e19;
                }
            }
        }
    n19:
        i++;
    c19:
        if (i <= 7) goto b19;
    e19:
        return cnt;
    case 3:
    default:
        return 0;
    }
}
