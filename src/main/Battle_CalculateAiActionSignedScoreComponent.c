#include "types.h"
extern s32 Battle_RollScaledAiActionScore(u32 aiContext, s32 baseScore);
extern s32 Ability_IsKindTen(u32 abilityId);
typedef struct { u8 p[0x18]; u32 evaluatedOutcomeFlags; u8 p1c[8]; u16 abilityId; s16 averageHitChance; } AiSignedScoreCandidatePrefixView;

s32 Battle_CalculateAiActionSignedScoreComponent(u32 aiContext, AiSignedScoreCandidatePrefixView *actionCandidate)
{
    u32 evaluatedOutcomeFlags = actionCandidate->evaluatedOutcomeFlags;
    if (evaluatedOutcomeFlags & 0x40) return Battle_RollScaledAiActionScore(aiContext, actionCandidate->averageHitChance);
    if (evaluatedOutcomeFlags & 0x80) return -Battle_RollScaledAiActionScore(aiContext, actionCandidate->averageHitChance);
    return Ability_IsKindTen(actionCandidate->abilityId) != 0;
}
