#include "ability_data.h"

BOOL Ability_UsesNegatedTargetValueForAiSelfEvaluation(s32 abilityId) { return AbilityData_GetRecord(abilityId)->flags.bits.unk_27 != 0; }
