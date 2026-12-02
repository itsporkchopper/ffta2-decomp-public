#include "ability_data.h"

BOOL Ability_HasEffectType2A(s32 abilityId)
{
    AbilityDataRecord *abilityData = AbilityData_GetRecord(abilityId);
    if (abilityData->effects[0].eligibility == 0x2a) return 1;
    if (abilityData->effects[1].eligibility == 0x2a) return 1;
    if (abilityData->effects[2].eligibility == 0x2a) return 1;
    return abilityData->effects[3].eligibility == 0x2a;
}
