#include "ability_data.h"

BOOL Ability_HasBeyondUnitRelocationOperation(s32 abilityId)
{
    AbilityDataRecord *abilityData = AbilityData_GetRecord(abilityId);
    if (abilityData->effects[0].operation == 0xa9) return 1;
    if (abilityData->effects[1].operation == 0xa9) return 1;
    if (abilityData->effects[2].operation == 0xa9) return 1;
    return abilityData->effects[3].operation == 0xa9;
}
