#include "types.h"
extern s32 Unit_IgnoresAbilityReflection(u32 unit);
extern s32 Ability_IsReflectable(u32 abilityId);
extern s32 Unit_CanReflectAbilities(u32 unit);
extern s32 Unit_HasRecordedAbilityReflection(u32 unit);
#include "battle_action.h"

void Battle_ExcludeAiReflectedAbilityTarget(UnitAiRuntime *aiContext, AiActionCandidate *candidate, s32 unitComparisonResult)
{
    if (candidate->candidateFlags & 8) return;
    if (Unit_IgnoresAbilityReflection(aiContext->actingUnit) != 0) return;
    if (Ability_IsReflectable(candidate->abilityId) == 0) return;
    if (unitComparisonResult == 0 && Unit_CanReflectAbilities(candidate->targetUnit) != 0) goto ok;
    if (Unit_HasRecordedAbilityReflection(candidate->targetUnit) == 0) return;
ok:
    candidate->candidateFlags |= 8;
    candidate->evaluatedOutcomeFlags = 0;
}
