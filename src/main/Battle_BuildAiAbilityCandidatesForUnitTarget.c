#include "types.h"

typedef struct { u8 x, y; } Pr;
typedef struct { u32 f0; u8 pad4[4]; u8 w; u8 h; u8 pad[0x1084 - 0xa]; s32 n; } S;
typedef struct { u8 pad[5]; u8 f5; } Inf;
typedef struct { u8 pad[0x38]; u32 f38; u8 pad2[8]; } Res;

extern s32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *p, u32 a);
extern s32 Unit_GetFootprintTiles(u8 *buf, u32 a, u32 b, u32 c);
extern u32 Unit_GetNthWeapon(u32 a, u32 b);
extern s32 Battle_BuildAbilityTileList(u8 *buf, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 g, s32 h);
extern s32 Battle_CheckAbilityPlacementTile(u32 a, u32 b, u32 x, u32 y);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(u8 *q, u32 x, u32 y, u32 n);
extern s32 Unit_FootprintIntersectsTileList(u8 *p, s32 n, u32 a);
extern s32 Battle_UsesItemArcTargetResolution(u32 a, u32 b);
extern Inf *ItemData_GetRecord(u32 id);
extern s32 BattleVisual_BuildTileToTileArc(u32 a, u32 b, u32 x, u32 y, u32 px, u32 py, u32 f5, Res *r, u32 z);
extern s32 Battle_ScoreAiAbilityFootprint(void *s, u8 *base, s32 n, u32 b, u32 x, u32 y, u32 z);
extern u8 *Battle_GetAiGridCellRecord(S *s, u32 x, u32 y);
extern u8 *Battle_AllocateAiPositionCandidate(S *s);
extern u32 Rand_NextU32(u32 a);

#pragma opt_strength_reduction off
s32 Battle_BuildAiAbilityCandidatesForUnitTarget(S *s, u32 a, u32 c, s32 flag)
{
    s32 j;
    s32 m;
    s32 cnt;
    Pr buf[10];
    u8 *q2;
    u32 lim;
    u8 *e;
    Res res;
    s32 x;
    s32 r;
    s32 k;
    Pr *r7;
    u32 id;
    u8 *q;
    Pr *p;
    s32 n1;
    u8 *base1;
    u8 *bb;
    s32 y;

    if (flag >= 0) {
        lim = flag & 0xff;
    } else {
        lim = Unit_GetBattleSlotProperty(s->f0, 0x34) & 0xff;
    }
    s->n = 0;
    q = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, s->f0);
    x = Unit_GetBattleSlotProperty(c, 0x2e);
    y = Unit_GetBattleSlotProperty(c, 0x2f);
    cnt = Unit_GetFootprintTiles((u8 *)buf, c, x & 0xff, y & 0xff);
    id = Unit_GetNthWeapon(s->f0, 0);
    bb = (u8 *)s + 0x10808;
    base1 = (u8 *)s + 0x10008;
    k = 0;
    goto kc;
kb:
    p = &buf[k];
    n1 = Battle_BuildAbilityTileList(base1, s->f0, id, a, 0x10, p->x, p->y, (s8)p->x, (s8)p->y);
    j = 0;
    goto jc;
jb:
    r7 = &((Pr *)base1)[j];
    if (Battle_CheckAbilityPlacementTile(s->f0, a, ((Pr *)base1)[j].x, r7->y) == 0) goto next;
    if (Battle_IsActorTileAllowedBySearchAndObjects(q, r7->x, r7->y, lim) == 0) goto next;
    m = Battle_BuildAbilityTileList(bb, s->f0, id, a, 1, r7->x, r7->y, (s8)p->x, (s8)p->y);
    if (Unit_FootprintIntersectsTileList(bb, m, c) == 0) goto next;
    if (Battle_UsesItemArcTargetResolution(id, a) != 0) {
        Inf *o = ItemData_GetRecord(id);
        if (BattleVisual_BuildTileToTileArc(s->f0, c, r7->x, r7->y, p->x, p->y, o->f5, &res, 0) == 0) goto next;
        if (res.f38 != c) goto next;
    }
    r = Battle_ScoreAiAbilityFootprint(s, bb, m, a, r7->x, r7->y, s->f0);
    if (r == 0) goto next;
    if (r > 0xff) r = 0xff;
    if (r < 0) r = 0;
    q2 = Battle_GetAiGridCellRecord(s, r7->x, r7->y);
    e = Battle_AllocateAiPositionCandidate(s);
    if (e == 0) {
        return s->n;
    }
    *(Pr *)(e + 4) = *(Pr *)q2;
    *(Pr *)(e + 6) = *(Pr *)(q2 + 2);
    e[6] = r;
    e[7] = Rand_NextU32(0);
    e[2] = p->x;
    e[3] = p->y;
    e[0] = r7->x;
    e[1] = r7->y;
next:
    j++;
jc:
    if (j < n1) goto jb;
    k++;
kc:
    if (k < cnt) goto kb;
    return s->n;
}
