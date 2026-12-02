#include "types.h"

extern void Unit_SetAbilityLearned(s32 unit, s32 b, s32 abilityId, s32 kind, s32 learned);

void Unit_LearnAbility(s32 unit, s32 k, s32 abilityId, s32 kind)
{
    Unit_SetAbilityLearned(unit, k, abilityId, kind, 1);
}
