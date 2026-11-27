#include "types.h"

typedef struct { u8 x, y; } Pr;
typedef struct { u32 f0; u8 pad4[4]; u8 w; u8 h; u8 pad[0x1084 - 0xa]; s32 n; } S;
typedef struct { u8 pad[0x20]; u32 f20; } O;

extern s32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *p, u32 a);
extern s32 Unit_GetFootprintTiles(u8 *buf, u32 a, u32 b, u32 c);
extern u32 Unit_GetNthWeapon(u32 a, u32 b);
extern s32 Battle_BuildAbilityTileList(u8 *buf, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 g, s32 h);
extern s32 Battle_CheckAbilityPlacementTile(u32 a, u32 b, u32 x, u32 y);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(u8 *q, u32 x, u32 y, u32 n);
extern s32 Unit_FootprintIntersectsTileList(u8 *p, s32 n, u32 a);
extern O *Battle_FindAiAbilityUnitRecord(S *s, u32 a, u32 b);
extern s32 Battle_IsAiAbilityTargetRecordAllowed(S *s, u32 a, u32 b, O *o);
extern s32 Battle_ScoreAiAbilityFootprint(void *s, u8 *base, s32 n, u32 b, u32 x, u32 y, u32 z);
extern u8 *Battle_GetAiGridCellRecord(S *s, u32 x, u32 y);
extern u8 *Battle_AllocateAiPositionCandidate(S *s);
extern u32 Rand_NextU32(u32 a);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 Battle_BuildAiAbilityPositionCandidates(S *s, u32 a, u32 c, s32 flag)
{
    u8 *base0;
    s32 k;
    s32 i;
    s32 y;
    Pr buf[10];
    s32 n1;
    s32 r;
    s32 j;
    s32 m;
    s32 n2;
    Pr *bk;
    s32 x;
    s32 r7;
    u8 *base1;
    u8 *base2;
    u8 *q2;
    Pr *p;
    u32 id;
    u8 *e;
    O *o;
    s32 cnt;
    u8 lim;
    s32 v;
    Pr *p2;
    u8 *q;

    o = Battle_FindAiAbilityUnitRecord(s, a, c);
    if (o == 0) {
        return 0;
    }
    if (o->f20 & 0x200) {
        return 0;
    }
    if (o->f20 & 0x108) {
        return 0;
    }
    id = Unit_GetNthWeapon(s->f0, 0);
    s->n = 0;
    if (flag >= 0) {
        lim = flag & 0xff;
    } else {
        lim = Unit_GetBattleSlotProperty(s->f0, 0x34) & 0xff;
    }
    q = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, s->f0);
    x = Unit_GetBattleSlotProperty(c, 0x2e);
    y = Unit_GetBattleSlotProperty(c, 0x2f);
    cnt = Unit_GetFootprintTiles((u8 *)buf, c, x & 0xff, y & 0xff);
    base0 = (u8 *)s + 8;
    base1 = base0 + 0x10000;
    base2 = base0 + 0x10800;
    k = 0;
    goto kc;
kb:
    bk = &buf[k];
    if (s->f0 == c) {
        n1 = Battle_BuildAbilityTileList(base2, s->f0, id, a, 0, bk->x, bk->y, (s8)bk->x, (s8)bk->y);
    } else {
        n1 = Battle_BuildAbilityTileList(base2, s->f0, id, a, 0x11, bk->x, bk->y, (s8)bk->x, (s8)bk->y);
    }
    j = 0;
    goto jc;
jb:
    p = &((Pr *)base2)[j];
    m = Battle_BuildAbilityTileList(base0 + 0x10c00, s->f0, id, a, 0x11, p->x, p->y, (s8)p->x, (s8)p->y);
    if (Unit_FootprintIntersectsTileList(base0 + 0x10c00, m, c) == 0) goto jnext;
    v = 0;
    if (s->f0 == c) {
        v = Battle_IsAiAbilityTargetRecordAllowed(s, a, c, o);
    }
    if (v != 0) {
        r = Battle_ScoreAiAbilityFootprint(s, base0 + 0x10c00, m, a, p->x, p->y, s->f0);
    } else {
        r = Battle_ScoreAiAbilityFootprint(s, base0 + 0x10c00, m, a, 0xff, 0xff, 0);
    }
    if (r == 0) goto jnext;
    n2 = Battle_BuildAbilityTileList(base1, s->f0, id, a, 0x10, p->x, p->y, (s8)p->x, (s8)p->y);
    i = 0;
    goto ic;
ib:
    p2 = &((Pr *)base1)[i];
    if (Battle_CheckAbilityPlacementTile(s->f0, a, ((Pr *)base1)[i].x, p2->y) == 0) goto inext;
    if (Battle_IsActorTileAllowedBySearchAndObjects(q, p2->x, p2->y, lim) == 0) goto inext;
    r7 = Battle_ScoreAiAbilityFootprint(s, base0 + 0x10c00, m, a, p2->x, p2->y, s->f0);
    if (r7 == 0) goto inext;
    if (r7 > 0xff) r7 = 0xff;
    if (r7 < 0) r7 = 0;
    q2 = Battle_GetAiGridCellRecord(s, p2->x, p2->y);
    e = Battle_AllocateAiPositionCandidate(s);
    if (e == 0) {
        return s->n;
    }
    *(Pr *)(e + 4) = *(Pr *)q2;
    *(Pr *)(e + 6) = *(Pr *)(q2 + 2);
    e[6] = r7;
    e[7] = Rand_NextU32(0);
    e[2] = p->x;
    e[3] = p->y;
    e[0] = p2->x;
    e[1] = p2->y;
inext:
    i++;
ic:
    if (i < n2) goto ib;
jnext:
    j++;
jc:
    if (j < n1) goto jb;
    k++;
kc:
    if (k < cnt) goto kb;
    return s->n;
}
