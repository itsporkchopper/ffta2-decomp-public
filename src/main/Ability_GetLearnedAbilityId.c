#include "ability_data.h"

u32 Ability_GetLearnedAbilityId(s32 abilityId)
{
    AbilityDataRecord *abilityData = AbilityData_GetRecord(abilityId);
    if (abilityData->flags.bits.flag04) return abilityData->unk_32;
    return 0;
}
