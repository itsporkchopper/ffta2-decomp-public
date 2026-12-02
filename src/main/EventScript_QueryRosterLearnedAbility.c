#include "types.h"
extern s32 UnitRoster_HasLearnedAbility(s32 abilityId, s32 b);
s32 EventScript_QueryRosterLearnedAbility(s32 abilityId)
{
    return UnitRoster_HasLearnedAbility(abilityId, 1);
}
