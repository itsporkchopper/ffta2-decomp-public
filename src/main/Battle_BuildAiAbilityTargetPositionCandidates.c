#include "ability_data.h"
#include "battle_action.h"

extern AiActionCandidate *Battle_FindAiAbilityUnitRecord(UnitAiRuntime *aiContext, u32 abilityId, u32 targetUnit);
extern s32 Battle_BuildAiAbilityCandidateAtCurrentTile(UnitAiRuntime *aiContext, u32 abilityId, u32 targetUnit);
extern s32 Battle_BuildAiPlacementPositionCandidates(UnitAiRuntime *aiContext, u32 abilityId, u32 targetUnit);
extern s32 Ability_UsesSelfCenteredTargeting(u32 abilityId);
extern s32 Ability_UsesDiamondTargetingExceptAdjacentCase(u32 abilityId);
extern s32 Battle_BuildAiSelfTargetPositionCandidates(UnitAiRuntime *aiContext, u32 abilityId, s32 searchNodeValueLimitOverride);
extern s32 Battle_BuildAiAbilityPositionCandidates(UnitAiRuntime *aiContext, u32 abilityId, u32 targetUnit, u32 searchNodeValueLimitOverride);
extern s32 Battle_BuildAiAbilityCandidatesForUnitTarget(UnitAiRuntime *aiContext, u32 abilityId, u32 targetUnit, u32 searchCostLimitOverride);

s32 Battle_BuildAiAbilityTargetPositionCandidates(UnitAiRuntime *aiRuntime, u32 abilityId, u32 targetUnit, u32 movementSearchLimit)
{
    AiActionCandidate *abilityUnitRecord;
    AbilityDataRecord *abilityData;
    u32 outcomeFlags;
    abilityUnitRecord = Battle_FindAiAbilityUnitRecord(aiRuntime, abilityId, targetUnit);
    abilityData = AbilityData_GetRecord(abilityId);
    if (!abilityData->flags.bits.flag01) {
        if (aiRuntime->actingUnit == targetUnit) {
            return 0;
        }
    } else if (aiRuntime->actingUnit == targetUnit && abilityUnitRecord != 0) {
        if (abilityUnitRecord->candidateFlags & 8) {
            return 0;
        }
        outcomeFlags = abilityUnitRecord->evaluatedOutcomeFlags;
        if ((outcomeFlags & 7) == 1 || (outcomeFlags & 0x40)) {
            return 0;
        }
    }
    if (abilityUnitRecord != 0 && (abilityUnitRecord->candidateFlags & 0x100)) {
        return 0;
    }
    if (abilityData->areaKind == ABILITY_AREA_0B) {
        return Battle_BuildAiAbilityCandidateAtCurrentTile(aiRuntime, abilityId, targetUnit);
    }
    if (abilityData->areaKind == ABILITY_AREA_05) {
        return Battle_BuildAiPlacementPositionCandidates(aiRuntime, abilityId, targetUnit);
    }
    if (Ability_UsesSelfCenteredTargeting(abilityId) != 0) {
        if (aiRuntime->actingUnit == targetUnit) {
            return Battle_BuildAiSelfTargetPositionCandidates(aiRuntime, abilityId, -1);
        }
        return Battle_BuildAiAbilityPositionCandidates(aiRuntime, abilityId, targetUnit, movementSearchLimit);
    }
    if (Ability_UsesDiamondTargetingExceptAdjacentCase(abilityId) == 0) {
        return Battle_BuildAiAbilityCandidatesForUnitTarget(aiRuntime, abilityId, targetUnit, movementSearchLimit);
    }
    if (aiRuntime->actingUnit == targetUnit) {
        return Battle_BuildAiSelfTargetPositionCandidates(aiRuntime, abilityId, -1);
    }
    return Battle_BuildAiAbilityPositionCandidates(aiRuntime, abilityId, targetUnit, movementSearchLimit);
}
