#include "battle_action.h"
extern AiActionList *Battle_GetCurrentAiActionList(UnitAiRuntime *aiContext);
extern void Battle_NormalizeAiActionCandidateScores(UnitAiRuntime *aiContext);
extern s32 Battle_GetMaxAiActionScoreOrZero(UnitAiRuntime *aiContext);
s32 Battle_PromoteAiActionCandidatesForUnit(UnitAiRuntime *aiContext, s32 targetUnit, s32 normalizeScores)
{
    AiActionCandidate *actionCandidate; s32 maxScore; s32 promotedCandidateCount = 0;
    if (normalizeScores != 0) Battle_NormalizeAiActionCandidateScores(aiContext);
    maxScore = Battle_GetMaxAiActionScoreOrZero(aiContext); actionCandidate = Battle_GetCurrentAiActionList(aiContext)->head;
    goto cond;
body:
    if (actionCandidate->targetUnit == targetUnit && actionCandidate->score > 0) {
        actionCandidate->score = actionCandidate->score + maxScore + 1;
        promotedCandidateCount++;
    }
    actionCandidate = actionCandidate->next;
cond:
    if (actionCandidate != 0) goto body;
    return promotedCandidateCount;
}
