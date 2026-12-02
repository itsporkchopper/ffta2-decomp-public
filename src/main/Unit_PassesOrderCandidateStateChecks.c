#include "types.h"
#pragma opt_propagation off
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern s32 Unit_TestKoStatus(s32 unit);
extern s32 Unit_TestFlag(s32 unit, s32 k);
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);

static inline s32 chk(s32 id)
{
    return (Unit_GetProperty(id, 8) & 0x80) != 0;
}

s32 Unit_PassesOrderCandidateStateChecks(s32 id)
{
    s32 fl;
    if (id == 0) return 0;
    if (!chk(id)) return 0;
    if (Unit_TestKoStatus(id) != 0) return 0;
    if (Unit_TestFlag(id, 9) != 0) return 0;
    fl = Unit_GetBattleSlotProperty(id, 0x33) == 0 ? 0 : (fl = 0, 1);
    return fl;
}
