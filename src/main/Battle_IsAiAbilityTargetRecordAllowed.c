#include "battle_action.h"
extern AiActionCandidate *Battle_FindAiAbilityUnitRecord(UnitAiRuntime *aiContext, u32 abilityId, u32 targetUnit);
extern s32 Ability_PassesAiFilterModeOne(u32 abilityId);
extern s32 Ability_PassesAiFilterModeFour(u32 abilityId);
extern s32 Battle_CalculateAndTestAbilityTargetOutcome(u32 targetUnit, u32 sourceUnit, u32 abilityId);
s32 Battle_IsAiAbilityTargetRecordAllowed(UnitAiRuntime *aiContext, u32 abilityId, u32 targetUnit, AiActionCandidate *abilityUnitRecord)
{
    if (abilityUnitRecord == 0) abilityUnitRecord = Battle_FindAiAbilityUnitRecord(aiContext, abilityId, targetUnit);
    if (abilityUnitRecord != 0) {
        u32 outcomeFlags = abilityUnitRecord->evaluatedOutcomeFlags;
        u32 outcomeClass = outcomeFlags & 7;
        if (outcomeClass == 1 || (outcomeFlags & 0x40) || (outcomeFlags & 0x400)) return 0;
        if (outcomeClass == 0) {
            if (outcomeFlags & 8) return 0;
            if (Ability_PassesAiFilterModeOne(abilityId) != 0 || Ability_PassesAiFilterModeFour(abilityId) != 0) return 0;
        }
        return 1;
    }
    return Battle_CalculateAndTestAbilityTargetOutcome(aiContext->actingUnit, targetUnit, abilityId);
}
