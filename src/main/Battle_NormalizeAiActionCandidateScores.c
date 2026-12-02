#include "battle_action.h"

extern AiActionList *Battle_GetCurrentAiActionList(UnitAiRuntime *aiContext);

void Battle_NormalizeAiActionCandidateScores(UnitAiRuntime *aiContext)
{
    AiActionCandidate *actionCandidate = Battle_GetCurrentAiActionList(aiContext)->head;
    goto cond;
body:
    if (actionCandidate->score < 0) {
        actionCandidate->score = -1;
    } else if (actionCandidate->score > 0) {
        actionCandidate->score = 1;
    }
    actionCandidate = actionCandidate->next;
cond:
    if (actionCandidate != 0) goto body;
}
