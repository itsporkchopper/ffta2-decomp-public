#include "types.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; } C;
typedef struct { u8 p[0xb]; u8 b; u8 p2[0x14]; u32 pad0 : 1; u32 f1 : 1; u32 pad2 : 17; u32 f19 : 1; } R;
typedef struct { u32 u; u8 b4; u8 b5; u8 p6[2]; u8 b8; u8 b9; } O;
extern u16 *Battle_GetAiTargetTileIndexList(O *o);
extern u8 *Battle_GetContext(void);
extern u32 UnitActor_FindByUnit(u8 *g, u32 u);
extern s32 Battle_ClassifyAiAbilityTargetEligibility(O *o, u32 a, u32 b);
extern s32 Unit_GetBattleSlotProperty(u32 u, s32 v);
extern s32 Unit_GetFootprintTiles(u8 *buf, u32 a, u32 x, u32 y);
extern u16 Unit_GetNthWeapon(u32 u, s32 v);
extern R *AbilityData_GetRecord(u32 b);
extern s32 Battle_CheckAbilityPlacementTile(u32 u, u32 b, u32 x, u32 y);
extern C *Battle_GetAiGridCellRecord(O *o, u32 x, u32 y);
extern s32 Battle_BuildAbilityTileList(u8 *p, u32 u, u16 r, u32 b, s32 f, s32 a, s32 c, s8 d, s32 e);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(u32 q, u32 x, u32 y, s32 z);
extern s32 Ability_UsesDiamondTargetingExceptAdjacentCase(u32 b);
extern u32 Battle_FindFilteredUnitAtFootprintTile(u32 u, u32 x, u32 y, u32 bx, u32 by);
extern s32 Unit_FootprintIntersectsTileList(u8 *p, s32 n, u32 a);
extern s32 Battle_ScoreAiAbilityFootprint(O *o, u8 *p, s32 n, u32 b, u32 x, u32 y, s32 z);
extern s32 Battle_HasAiTargetTileIndex(O *o, u32 w);
s32 Battle_BuildScoredAiTargetTileList(O *o, u32 a, u32 b)
{
    s32 ii;
    s32 cnt1;
    s32 ay;
    s32 i;
    u16 r;
    u8 sx;
    u8 sy;
    u32 q;
    R *rr;
    u16 *t;
    u8 buf[0x14];
    s32 n;
    s32 dummy_;
    s32 j;
    s32 cnt2;
    s32 cnt3;
    s32 ay2;
    s32 ax;
    t = Battle_GetAiTargetTileIndexList(o);
    q = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, o->u);
    if (Battle_ClassifyAiAbilityTargetEligibility(o, a, b) <= 0) return 0;
    sx = Unit_GetBattleSlotProperty(o->u, 0x2e) & 0xff;
    sy = Unit_GetBattleSlotProperty(o->u, 0x2f) & 0xff;
    ax = Unit_GetBattleSlotProperty(a, 0x2e) & 0xff;
    ay = Unit_GetBattleSlotProperty(a, 0x2f) & 0xff;
    cnt1 = Unit_GetFootprintTiles(buf, a, ax, ay);
    r = Unit_GetNthWeapon(o->u, 0);
    n = (s16)o->b8 * (s16)o->b9;
    i = 0;
    goto ci;
bi:
    ((u8 *)o + i * 4 + 0x11000)[0xe] = 0;
    i++;
ci:
    if (i < n) goto bi;
    t[0x400] = 0;
    rr = AbilityData_GetRecord(b);
    if (a == o->u) goto end;
    if (rr->b == 5) {
        u32 yy;
        s32 x;
        s32 y;
        u16 *cp;
        y = 0;
        goto cy;
    by:
        x = 0;
        goto cx;
    bx:
        if (Battle_CheckAbilityPlacementTile(o->u, b, x & 0xff, y & 0xff) != 0) {
            C *e = Battle_GetAiGridCellRecord(o, x & 0xff, y & 0xff);
            e->b2 = 0xff - e->b0;
            t[t[0x400]] = o->b8 * (y & 0xff) + (x & 0xff);
            t[0x400]++;
        }
        x++;
    cx:
        if (x < o->b8) goto bx;
        y++;
    cy:
        if (y < o->b9) goto by;
        goto end;
    } else {
        u8 *base;
        u16 *cp;
        u8 *p6;
        u8 *p7;
        base = (u8 *)o + 8;
        p6 = base + 0x10000;
        p7 = base + 0x10800;
        ii = 0;
        goto cii;
    bii:
        ax = buf[ii * 2];
        ay2 = (buf + ii * 2)[1];
        cnt2 = Battle_BuildAbilityTileList(p6, o->u, r, b, 0x10, ax, ay2, (s8)sx, (s8)sy);
        j = 0;
        cp = &t[0x400];
        goto cj;
    bj:
        if (Battle_IsActorTileAllowedBySearchAndObjects(q, p6[j * 2], (p6 + j * 2)[1], 0xff) == 0) goto nj;
        cnt3 = Battle_BuildAbilityTileList(p7, o->u, r, b, 1, p6[j * 2], (p6 + j * 2)[1], (s8)ax, (s8)ay2);
        if (Ability_UsesDiamondTargetingExceptAdjacentCase(b) == 0 || rr->f19 == 0) {
            u32 c;
            s32 k;
            u32 w;
            c = Battle_FindFilteredUnitAtFootprintTile(o->u, ax, ay2, o->b4, o->b5);
            if (c == 0) goto nj;
            if (rr->f1 == 0 && c == o->u) goto nj;
            if (Unit_FootprintIntersectsTileList(p7, cnt3, a) == 0) goto nj;
            k = Battle_ScoreAiAbilityFootprint(o, p7, cnt3, b, p6[j * 2], (p6 + j * 2)[1], 0);
            if (k == 0) goto nj;
            Battle_GetAiGridCellRecord(o, ax, ay2)->b2 = k;
            w = (u16)(o->b8 * ay2 + ax);
            if (Battle_HasAiTargetTileIndex(o, w) != 0) goto nj;
            t[t[0x400]] = w;
            t[0x400]++;
            goto nii;
        } else {
            s32 m;
            m = 0;
            goto cm;
        bm:
            {
                s32 c3;
                s32 k;
                u32 w;
                c3 = Battle_BuildAbilityTileList(base + 0x10c00, o->u, r, b, 1, p6[j * 2], (p6 + j * 2)[1], (s8)p7[m * 2], (s8)(p7 + m * 2)[1]);
                if (c3 == 0) goto nm;
                if (Unit_FootprintIntersectsTileList(base + 0x10c00, c3, a) == 0) goto nm;
                k = Battle_ScoreAiAbilityFootprint(o, base + 0x10c00, c3, b, p6[j * 2], (p6 + j * 2)[1], 0);
                if (k == 0) goto nm;
                Battle_GetAiGridCellRecord(o, p7[m * 2], (p7 + m * 2)[1])->b2 = k;
                w = (u16)(o->b8 * (p7 + m * 2)[1] + p7[m * 2]);
                if (Battle_HasAiTargetTileIndex(o, w) != 0) goto nm;
                t[*cp] = w;
                (*cp)++;
            }
        nm:
            m++;
        cm:
            if (m < cnt3) goto bm;
        }
    nj:
        j++;
    cj:
        if (j < cnt2) goto bj;
    nii:
        ii++;
    cii:
        if (ii < cnt1) goto bii;
    }
end:
    return t[0x400] != 0;
}
