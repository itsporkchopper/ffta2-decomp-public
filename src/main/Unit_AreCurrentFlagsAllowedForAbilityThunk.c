#include "types.h"
extern s32 Unit_AreCurrentFlagsAllowedForAbility(u32 unit, u32 abilityId);
s32 Unit_AreCurrentFlagsAllowedForAbilityThunk(u32 unit, u32 abilityId)
{
    return Unit_AreCurrentFlagsAllowedForAbility(unit, abilityId);
}
