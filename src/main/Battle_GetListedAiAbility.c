#include "battle_action.h"
extern UnitAiAbilityList *Battle_GetCurrentAiAbilityList(UnitAiRuntime *aiContext);
u32 Battle_GetListedAiAbility(UnitAiRuntime *aiContext, s32 listIndex)
{
    s32 i;
    UnitAiAbilityRecord *abilityRecord;
    abilityRecord = Battle_GetCurrentAiAbilityList(aiContext)->head;
    i = 0;
    goto c;
b:
    if (i == listIndex) return abilityRecord->abilityId;
    abilityRecord = abilityRecord->next;
    i++;
c:
    if (abilityRecord != 0) goto b;
    return 0;
}
