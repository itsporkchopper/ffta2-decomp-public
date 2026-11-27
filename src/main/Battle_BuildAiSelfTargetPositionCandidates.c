#include "types.h"

typedef struct { u8 x, y; } Pr;
typedef struct { u32 f0; u8 pad4[4]; u8 w; u8 h; u8 pad[0x1084 - 0xa]; s32 n; } S;
typedef struct { u8 pad[0x10]; u32 f10; } Ent;
typedef struct { u16 arr[0x400]; u16 cnt; } W;

extern void *__alloca(u32 n);
extern s32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *p, u32 a);
extern s32 Battle_IsTileAllowedForCollection(u8 x, u8 y);
extern s32 Battle_FindFirstAiActionCandidateByAbility(S *s, u32 id);
extern Ent *Battle_GetAiActionCandidateByIndex(S *s, s32 k);
extern s32 Battle_FindNextAiActionCandidateByAbility(S *s, s32 k, u32 id);
extern s32 Battle_CollectAiAbilityTilesForUnitFootprint(S *s, u8 *list, u32 idx, u32 b, u32 c, u32 d, u32 e);
extern void Battle_ApplyAiTargetEligibilityToPositionGrid(S *s, s8 *buf, u32 c, u32 d, u8 *list, s32 count);
extern W *Battle_GetAiTargetTileIndexList(S *s);
extern s32 _s32_div_f(s32 a, s32 b);
extern u8 *Battle_GetAiGridCellRecord(S *s, u8 x, u8 y);
extern s32 Array_ReadSignedByteGridCell(S *s, s8 *buf, u8 x, u8 y);
extern u32 Array_GetSortedGridCoordinates(S *s, s32 i, u8 *r, u8 *q);
extern s32 Battle_CheckAbilityPlacementTile(u32 a, u32 b, u32 x, u32 y);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(u8 *q, s32 x, s32 y, u32 n);
extern s32 Battle_ScoreAiAbilityFootprint(void *s, u8 *base, u32 n, u32 b, u32 x, u32 y, u32 z);
extern u8 *Battle_AllocateAiPositionCandidate(S *s);
extern u32 Rand_NextU32(u32 a);

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
s32 Battle_BuildAiSelfTargetPositionCandidates(S *s, u32 id, s32 flag, s32 x)
{
    s32 ij;
    s32 cnt2;
    u8 t;
    u8 *base;
    s32 total;
    W *w;
    u8 *q;
    s32 lim;
    u8 b2d;
    u8 b2c;
    s8 *buf;
    u16 *cp;
    s32 y;

    if (flag >= 0) {
        lim = flag & 0xff;
    } else {
        lim = Unit_GetBattleSlotProperty(s->f0, 0x34) & 0xff;
    }
    q = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, s->f0);
    total = (s16)s->w * (s16)s->h;
    buf = (s8 *)__alloca(total);
    {
        u8 yy;
        y = 0;
        goto yc;
    yb:
        x = 0;
        yy = y & 0xff;
        goto xc;
    xb:
        if (Battle_IsTileAllowedForCollection(x, yy) != 0) {
            buf[(u16)(s->w * yy + (x & 0xff))] = 1;
        } else {
            buf[(u16)(s->w * yy + (x & 0xff))] = -1;
        }
        x++;
    xc:
        if (x < s->w) goto xb;
        y++;
    yc:
        if (y < s->h) goto yb;
    }
    *(volatile s32 *)&s->n = 0;
    base = (u8 *)s + 8 + 0x10000;
    {
        Ent *ent;
        s32 k;
        u32 o;
        s32 ux;
        k = Battle_FindFirstAiActionCandidateByAbility(s, id);
        goto kc;
    kb:
        ent = Battle_GetAiActionCandidateByIndex(s, k);
        o = ent->f10;
        if (o != s->f0) {
            s32 uy;
            s32 c;
            ux = Unit_GetBattleSlotProperty(o, 0x2e);
            uy = Unit_GetBattleSlotProperty(o, 0x2f);
            c = Battle_CollectAiAbilityTilesForUnitFootprint(s, base, 0x200, ent->f10, id, ux & 0xff, uy & 0xff);
            Battle_ApplyAiTargetEligibilityToPositionGrid(s, buf, ent->f10, id, base, c);
        }
        k = Battle_FindNextAiActionCandidateByAbility(s, k, id);
    kc:
        if (k >= 0) goto kb;
    }
    {
        s32 wd;
        u8 *e2;
        w = Battle_GetAiTargetTileIndexList(s);
        cp = &w->cnt;
        ij = 0;
        *cp = 0;
        goto ic;
    ib:
        if (buf[ij] > 0) {
            wd = s->w;
            y = (u8)(ij / wd);
            x = (u8)(ij % wd);
            if (wd > x && s->h > y) {
                w->arr[w->cnt++] = ij;
                e2 = Battle_GetAiGridCellRecord(s, x, y);
                e2[2] = Array_ReadSignedByteGridCell(s, buf, x, y);
            }
        }
        ij++;
    ic:
        if (ij < total) goto ib;
    }
    {
        u8 *e;
        u8 *q2;
        s32 m;
        Pr *p;
        ij = 0;
        goto jc;
    jb:
        Array_GetSortedGridCoordinates(s, ij, &b2d, &b2c);
        cnt2 = Battle_CollectAiAbilityTilesForUnitFootprint(s, base, 0x200, s->f0, id, b2d, b2c);
        t = Array_ReadSignedByteGridCell(s, buf, b2d, b2c);
        m = 0;
        goto mc;
    mb:
        p = &((Pr *)base)[m];
        if (Battle_CheckAbilityPlacementTile(s->f0, id, ((Pr *)base)[m].x, p->y) == 0) goto mnext;
        if (Battle_IsActorTileAllowedBySearchAndObjects(q, (s8)p->x, (s8)p->y, lim) == 0) goto mnext;
        q2 = Battle_GetAiGridCellRecord(s, p->x, p->y);
        e = Battle_AllocateAiPositionCandidate(s);
        if (e == 0) {
            return s->n;
        }
        { u8 a = q2[0], b = q2[1]; e[4] = a; e[5] = b; }
        { u8 a = q2[2], b = q2[3]; e[6] = a; e[7] = b; }
        e[6] = t;
        e[7] = Rand_NextU32(0);
        e[2] = b2d;
        e[3] = b2c;
        e[0] = p->x;
        e[1] = p->y;
    mnext:
        m++;
    mc:
        if (m < cnt2) goto mb;
        ij++;
    jc:
        if (ij < w->cnt) goto jb;
    }
    return s->n;
}
