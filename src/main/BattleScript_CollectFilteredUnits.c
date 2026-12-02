#include "battle_context.h"
#include "unit_actor.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_GetUnit(UnitActor *n);
extern u32 Unit_GetProperty(void *unit, s32 i);
extern s32 Unit_TestFlagSafe(void *unit, s32 i);
extern s32 Unit_TestFlag(void *unit, s32 i);

static inline BOOL fl(void *unit, u32 flagMask)
{
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

#pragma opt_loop_invariants off
s32 BattleScript_CollectFilteredUnits(void **unitListOut, u32 filterMask)
{
    void *unit;
    UnitActor *actor;
    s32 count;
    count = 0;
    actor = Battle_GetContext()->actorManager.activeActorHead;
    goto c;
b:
    unit = UnitActor_GetUnit(actor);
    if (fl(unit, 0x20) && (filterMask & 4) == 0) goto nx;
    if (Unit_TestFlagSafe(unit, 1) != 0 && (filterMask & 8) == 0) goto nx;
    if (Unit_TestFlagSafe(unit, 2) != 0 && (filterMask & 0x10) == 0) goto nx;
    if (fl(unit, 1) && (filterMask & 1) == 0) goto nx;
    if (!fl(unit, 1) && (filterMask & 2) == 0) goto nx;
    if (Unit_TestFlag(unit, 0xe) != 0 && (filterMask & 0x20) == 0) goto nx;
    if (unitListOut != 0) {
        unitListOut[count] = unit;
    }
    count++;
nx:
    actor = actor->next;
c:
    if (actor != 0) goto b;
    return count;
}
