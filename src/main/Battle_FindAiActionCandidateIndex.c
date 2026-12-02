#include "battle_action.h"

extern AiActionList *Battle_GetCurrentAiActionList(UnitAiRuntime *aiContext);
extern AiActionCandidate *Battle_GetAiActionCandidateByIndex(UnitAiRuntime *aiContext, s32 candidateIndex);

s32 Battle_FindAiActionCandidateIndex(UnitAiRuntime *aiContext, s32 candidateIndex, s32 targetUnit, s32 abilityId)
{
    AiActionCandidate *candidate;
    Battle_GetCurrentAiActionList(aiContext);
    candidate = Battle_GetAiActionCandidateByIndex(aiContext, candidateIndex);
    goto cond;
body:
    if (targetUnit != 0) {
        if (candidate->targetUnit == targetUnit) return candidateIndex;
    } else if (abilityId >= 0) {
        if (candidate->abilityId == abilityId) return candidateIndex;
    }
    candidate = candidate->next;
    candidateIndex++;
cond:
    if (candidate != 0) goto body;
    return -1;
}
