#include "battle_action.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

u32 Battle_GetListedAiAbilityValue(UnitAiRuntime *aiContext, u32 abilityId)
{
    UnitAiAbilityList *abilityLists;
    u32 i;
    s32 j;
    UnitAiAbilityList *abilityList;
    s32 z;
    UnitAiAbilityRecord *abilityRecord;
    z = i = 0;
    goto c1;
b1:
    abilityLists = aiContext->abilityLists;
    abilityList = &abilityLists[i];
    j = z;
    goto c2;
b2:
    abilityRecord = &abilityList->records[j];
    if (abilityRecord->abilityId == abilityId) return abilityRecord->listedAbilityValue;
    j++;
c2:
    if (j < ((volatile UnitAiAbilityList *)abilityList)->abilityRecordCount) goto b2;
    i++;
c1:
    if (i < 2) goto b1;
    return 0;
}
