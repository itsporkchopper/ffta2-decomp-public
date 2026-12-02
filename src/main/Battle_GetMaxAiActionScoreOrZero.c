#include "battle_action.h"

extern AiActionList *Battle_GetCurrentAiActionList(UnitAiRuntime *aiContext);

s32 Battle_GetMaxAiActionScoreOrZero(UnitAiRuntime *aiContext)
{
    s32 maxScore = 0;
    AiActionCandidate *actionCandidate = Battle_GetCurrentAiActionList(aiContext)->head;
    goto cond;
body:
    {
        s32 candidateScore = actionCandidate->score;
        actionCandidate = actionCandidate->next;
        if (maxScore < candidateScore) maxScore = candidateScore;
    }
cond:
    if (actionCandidate != 0) goto body;
    return maxScore;
}
