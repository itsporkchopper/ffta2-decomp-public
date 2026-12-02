#include "ability_data.h"

BOOL Ability_PassesAiFilterModeFour(s32 abilityId) { return AbilityData_GetRecord(abilityId)->flags.bits.unk_26 != 0; }
