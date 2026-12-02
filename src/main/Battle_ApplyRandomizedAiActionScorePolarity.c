#include "battle_action.h"
extern void Rand_GenerateScaledSignedOffsetPair(AiActionCandidate *candidate, s32 *primaryValueRollOut, s32 *secondaryValueRollOut);
extern s32 Battle_CalculateAiActionSignedScoreComponent(UnitAiRuntime *aiContext, AiActionCandidate *actionCandidate);

void Battle_ApplyRandomizedAiActionScorePolarity(UnitAiRuntime *aiContext, AiActionCandidate *candidate)
{
    s32 primaryValueRoll, secondaryValueRoll, signedScoreComponent, scoreSum;
    Rand_GenerateScaledSignedOffsetPair(candidate, &primaryValueRoll, &secondaryValueRoll);
    signedScoreComponent = Battle_CalculateAiActionSignedScoreComponent(aiContext, candidate);
    if ((signedScoreComponent > 0 && primaryValueRoll < 0) || (signedScoreComponent > 0 && secondaryValueRoll < 0) || (signedScoreComponent < 0 && primaryValueRoll > 0) || (signedScoreComponent < 0 && secondaryValueRoll > 0)) {
        candidate->candidateFlags |= 8;
        candidate->score *= -1;
        return;
    }
    scoreSum = primaryValueRoll + (signedScoreComponent + secondaryValueRoll);
    if (scoreSum == 0) {
        candidate->score = -1;
        return;
    }
    if (candidate->candidateFlags & 1) {
        if (scoreSum >= 0) return;
        candidate->score *= -1;
    } else {
        if (scoreSum <= 0) return;
        candidate->score *= -1;
    }
}
