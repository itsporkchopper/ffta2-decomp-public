#include "ability_data.h"

BOOL Ability_PassesRestrictedAiAbilityFilter(s32 abilityId) {
    return AbilityData_GetRecord(abilityId)->flags.bits.flag05 != 0;
}
