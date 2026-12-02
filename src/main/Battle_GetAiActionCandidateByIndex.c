#include "battle_action.h"

extern AiActionList *Battle_GetCurrentAiActionList(UnitAiRuntime *aiContext);

AiActionCandidate *Battle_GetAiActionCandidateByIndex(UnitAiRuntime *aiContext, s32 candidateIndex)
{
    AiActionCandidate *actionCandidate = Battle_GetCurrentAiActionList(aiContext)->head;
    s32 i = 0;
    goto cond;
body:
    if (i == candidateIndex) return actionCandidate;
    actionCandidate = actionCandidate->next;
    i++;
cond:
    if (actionCandidate != 0) goto body;
    return 0;
}
