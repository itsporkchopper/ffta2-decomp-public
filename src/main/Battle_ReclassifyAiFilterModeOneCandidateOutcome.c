#include "types.h"
extern s32 Unit_HasRecordedAiFilterModeOneReclassificationBlock(u32 unit);
extern s32 Ability_PassesAiFilterModeOne(u32 abilityId);
extern s16 abs(s16 value);
typedef struct { u8 p0[0x10]; u32 targetUnit; u32 pad; u32 evaluatedOutcomeFlags; u8 p1c[8]; u16 abilityId; s16 averageHitChance; s16 targetPrimaryValueEstimate; s16 targetSecondaryValueEstimate; } AiFilterModeOneCandidatePrefixView;

void Battle_ReclassifyAiFilterModeOneCandidateOutcome(u32 a, AiFilterModeOneCandidatePrefixView *candidate, s32 unitComparisonResult, s32 recordedOutcomeAdjustmentEnabled)
{
    if (unitComparisonResult == 0 || candidate->abilityId == 0xdf) return;
    if (recordedOutcomeAdjustmentEnabled != 0 && Unit_HasRecordedAiFilterModeOneReclassificationBlock(candidate->targetUnit) != 0) return;
    if (Ability_PassesAiFilterModeOne(candidate->abilityId) == 0) return;
    if ((candidate->evaluatedOutcomeFlags & 7) != 2) return;
    candidate->evaluatedOutcomeFlags = (candidate->evaluatedOutcomeFlags & ~7) | 1;
    candidate->targetPrimaryValueEstimate = abs(candidate->targetPrimaryValueEstimate);
    candidate->targetSecondaryValueEstimate = abs(candidate->targetSecondaryValueEstimate);
}
