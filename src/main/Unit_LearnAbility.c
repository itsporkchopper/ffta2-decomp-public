#include "types.h"

extern void Unit_SetAbilityLearned(s32 a, s32 b, s32 c, s32 d, s32 e);

void Unit_LearnAbility(s32 unit, s32 b, s32 abilityId, s32 d)
{
    Unit_SetAbilityLearned(unit, b, abilityId, d, 1);
}
