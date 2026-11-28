#include "types.h"
#pragma opt_propagation off
extern s32 Unit_GetProperty(s32 a, s32 b);
extern s32 Unit_TestStateFlagOne(s32 a);
extern s32 Unit_TestFlag(s32 a, s32 b);
extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);

static inline s32 chk(s32 id)
{
    return (Unit_GetProperty(id, 8) & 0x80) != 0;
}

s32 Unit_PassesOrderCandidateStateChecks(s32 id)
{
    s32 fl;
    if (id == 0) return 0;
    if (!chk(id)) return 0;
    if (Unit_TestStateFlagOne(id) != 0) return 0;
    if (Unit_TestFlag(id, 9) != 0) return 0;
    fl = Unit_GetBattleSlotProperty(id, 0x33) == 0 ? 0 : (fl = 0, 1);
    return fl;
}
