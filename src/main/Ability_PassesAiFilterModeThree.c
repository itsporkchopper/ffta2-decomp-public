#include "ability_data.h"

BOOL Ability_PassesAiFilterModeThree(s32 abilityId) { return AbilityData_GetRecord(abilityId)->flags.bits.unk_25 != 0; }
