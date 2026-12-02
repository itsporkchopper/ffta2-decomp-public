#include "battle_action.h"

#pragma opt_strength_reduction off
AiActionCandidate *Battle_FindAiAbilityUnitRecordInList(AiActionList *actionList, u32 abilityId, s32 targetUnit)
{
    s32 i = 0;
    s32 recordTargetUnit;
    goto cond;
body:
    if (abilityId == actionList->candidates[i].abilityId && (recordTargetUnit = actionList->candidates[i].targetUnit, recordTargetUnit == targetUnit))
        return &actionList->candidates[i];
    i++;
cond:
    if (i < ((volatile AiActionList *)actionList)->candidateRecordCount) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
