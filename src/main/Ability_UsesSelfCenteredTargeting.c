#include "ability_data.h"

BOOL Ability_UsesSelfCenteredTargeting(s32 abilityId) { return AbilityData_GetRecord(abilityId)->areaKind == ABILITY_AREA_08; }
