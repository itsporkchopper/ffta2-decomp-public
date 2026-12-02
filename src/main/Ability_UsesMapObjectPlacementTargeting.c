#include "ability_data.h"

BOOL Ability_UsesMapObjectPlacementTargeting(s32 abilityId) {
    AbilityDataRecord *abilityData = AbilityData_GetRecord(abilityId);
    if (abilityData->effects[0].eligibility == 8 && abilityData->effects[0].operation == 0x96) return 1;
    return 0;
}
