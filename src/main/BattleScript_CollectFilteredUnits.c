#include "types.h"
typedef struct N { struct N *next; } N;
extern u8 *Battle_GetContext(void);
extern void *UnitActor_GetUnit(N *n);
extern u32 Unit_GetProperty(void *e, s32 i);
extern s32 Unit_TestFlagSafe(void *e, s32 i);
extern s32 Unit_TestFlag(void *e, s32 i);

static inline BOOL fl(void *e, u32 m)
{
    return (Unit_GetProperty(e, 8) & m) != 0;
}

#pragma opt_loop_invariants off
s32 BattleScript_CollectFilteredUnits(void **unitListOut, u32 filterMask)
{
    void *unit;
    N *actor;
    s32 count;
    count = 0;
    actor = *(N **)(Battle_GetContext() + 0xc358);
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
