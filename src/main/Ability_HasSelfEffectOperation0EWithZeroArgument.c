#include "ability_data.h"

BOOL Ability_HasSelfEffectOperation0EWithZeroArgument(s32 abilityId)
{
    AbilityDataRecord *abilityData = AbilityData_GetRecord(abilityId);
    s32 i = 0;
    u8 eligibility, operation, effectValue;
    goto cond;
body:
    switch (i) {
    case 0: eligibility = abilityData->effects[0].eligibility; operation = abilityData->effects[0].operation; effectValue = abilityData->effects[0].effectValue; break;
    case 1: eligibility = abilityData->effects[1].eligibility; operation = abilityData->effects[1].operation; effectValue = abilityData->effects[1].effectValue; break;
    case 2: eligibility = abilityData->effects[2].eligibility; operation = abilityData->effects[2].operation; effectValue = abilityData->effects[2].effectValue; break;
    case 3: eligibility = abilityData->effects[3].eligibility; operation = abilityData->effects[3].operation; effectValue = abilityData->effects[3].effectValue; break;
    }
    if (eligibility == 10 && effectValue == 0 && operation == 14) return 1;
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
