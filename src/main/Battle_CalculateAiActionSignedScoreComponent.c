#include "battle_action.h"
extern s32 Battle_RollScaledAiActionScore(UnitAiRuntime *aiContext, s32 baseScore);
extern s32 Ability_IsKindTen(u32 abilityId);

s32 Battle_CalculateAiActionSignedScoreComponent(UnitAiRuntime *aiContext, AiActionCandidate *actionCandidate)
{
    u32 evaluatedOutcomeFlags = actionCandidate->evaluatedOutcomeFlags;
    if (evaluatedOutcomeFlags & 0x40) return Battle_RollScaledAiActionScore(aiContext, actionCandidate->averageHitChance);
    if (evaluatedOutcomeFlags & 0x80) return -Battle_RollScaledAiActionScore(aiContext, actionCandidate->averageHitChance);
    return Ability_IsKindTen(actionCandidate->abilityId) != 0;
}
