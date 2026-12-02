#include "ability_data.h"

BOOL Ability_AllowsAiReferenceAbilityComparison(s32 abilityId) { return AbilityData_GetRecord(abilityId)->flags.bits.flag08 != 0; }
