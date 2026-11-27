#include "types.h"

typedef struct { void *p; } A;
typedef struct { u8 pad[0x20]; u32 f20; } K;
typedef u8 P2[2];

extern K *AbilityData_GetRecord(s32);
extern void *Unit_GetNthWeapon(void *, s32);
extern s32 Unit_GetFootprintTiles(void *, s32, s32, s32);
extern s32 Battle_CollectAiAbilityTilesForUnitFootprint(A *, void *, s32, s32, s32, s32, s32);
extern u32 Unit_GetBattleSlotProperty(void *, s32);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, void *);
extern s32 Battle_BuildAbilityTileList(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(void *, u32, u32, u32);

#pragma opt_lifetimes off
s32 Battle_TestAiAbilityTargetPositions(A *a, s32 b, s32 c, s32 d, s32 e)
{
    s32 cnt;
    s32 j;
    K *k;
    void *t;
    P2 *p;
    s32 n;
    u32 h;
    s32 i;
    P2 *q;
    void *w;
    u32 x;
    u32 y;
    k = AbilityData_GetRecord(e);
    p = (P2 *)((u8 *)a + 8 + 0x10000);
    t = Unit_GetNthWeapon(a->p, 0);
    if (((k->f20 << 30) >> 31) != 0) {
        n = Unit_GetFootprintTiles(p, b, c, d);
    } else {
        n = Battle_CollectAiAbilityTilesForUnitFootprint(a, p, 0x200, b, e, c, d);
    }
    if (n == 0) return 0;
    q = p + n;
    h = (u16)Unit_GetBattleSlotProperty(a->p, 0x34);
    w = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a->p);
    i = 0;
    goto icond;
ibody:
    y = p[i][1];
    x = p[i][0];
    cnt = Battle_BuildAbilityTileList(q, a->p, t, e, 0x10, x, y, (s8)x, (s8)y);
    j = 0;
    goto jcond;
jbody:
    if (Battle_IsActorTileAllowedBySearchAndObjects(w, q[i][0], q[i][1], h) != 0) return 1;
    j++;
jcond:
    if (j < cnt) goto jbody;
    i++;
icond:
    if (i < n) goto ibody;
    return 0;
}
