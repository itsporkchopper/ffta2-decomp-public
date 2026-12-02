#include "battle_action.h"
extern s32 Unit_HasRecordedAiFilterModeOneReclassificationBlock(u32 unit);
extern s32 Ability_PassesAiFilterModeOne(u32 abilityId);
extern s16 abs(s16 value);

void Battle_ReclassifyAiFilterModeOneCandidateOutcome(UnitAiRuntime *aiContext, AiActionCandidate *candidate, s32 unitComparisonResult, s32 recordedOutcomeAdjustmentEnabled)
{
    if (unitComparisonResult == 0 || candidate->abilityId == 0xdf) return;
    if (recordedOutcomeAdjustmentEnabled != 0 && Unit_HasRecordedAiFilterModeOneReclassificationBlock(candidate->targetUnit) != 0) return;
    if (Ability_PassesAiFilterModeOne(candidate->abilityId) == 0) return;
    if ((candidate->evaluatedOutcomeFlags & 7) != 2) return;
    candidate->evaluatedOutcomeFlags = (candidate->evaluatedOutcomeFlags & ~7) | 1;
    candidate->targetPrimaryValueEstimate = abs(candidate->targetPrimaryValueEstimate);
    candidate->targetSecondaryValueEstimate = abs(candidate->targetSecondaryValueEstimate);
}
