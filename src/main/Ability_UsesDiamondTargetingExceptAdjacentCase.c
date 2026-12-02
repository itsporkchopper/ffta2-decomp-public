#include "ability_data.h"

extern s32 Ability_UsesAdjacentDiamondTargeting(s32 abilityId);
BOOL Ability_UsesDiamondTargetingExceptAdjacentCase(s32 a) { AbilityDataRecord *abilityData = AbilityData_GetRecord(a); if (Ability_UsesAdjacentDiamondTargeting(a) != 0) return 0; return abilityData->areaKind == ABILITY_AREA_00; }
