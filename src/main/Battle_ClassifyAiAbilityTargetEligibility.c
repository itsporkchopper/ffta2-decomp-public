#include "ability_data.h"
#include "battle_action.h"
extern AiActionCandidate *Battle_FindAiAbilityUnitRecord(UnitAiRuntime *aiContext, u32 abilityId, u32 targetUnit);
extern s32 Battle_IsAiAbilityTargetRecordAllowed(UnitAiRuntime *aiContext, u32 abilityId, u32 targetUnit, AiActionCandidate *abilityUnitRecord);
extern s32 Unit_AreOnOpposingSides(u32 referenceUnit, u32 comparedUnit);
s32 Battle_ClassifyAiAbilityTargetEligibility(UnitAiRuntime *aiContext, u32 targetUnit, u32 abilityId)
{
    AiActionCandidate *abilityUnitRecord;
    AbilityDataRecord *abilityData;
    s32 targetRecordDisallowed;
    abilityUnitRecord = Battle_FindAiAbilityUnitRecord(aiContext, abilityId, targetUnit);
    if (abilityUnitRecord == 0) return 0;
    if (abilityUnitRecord->candidateFlags & 0x200) return -2;
    if (abilityUnitRecord->candidateFlags & 8) return 0;
    abilityData = AbilityData_GetRecord(abilityId);
    targetRecordDisallowed = Battle_IsAiAbilityTargetRecordAllowed(aiContext, abilityId, targetUnit, abilityUnitRecord) == 0 ? 1 : 0;
    if (abilityData->flags.bits.flag01 == 0 && aiContext->actingUnit == targetUnit) return 0;
    if (targetRecordDisallowed != 0) {
        if (abilityUnitRecord != 0) {
            if ((abilityUnitRecord->candidateFlags & 1) == 0) return -1;
        } else {
            if (Unit_AreOnOpposingSides(targetUnit, aiContext->actingUnit) == 0) return -1;
        }
    } else {
        if (abilityUnitRecord != 0) {
            if (abilityUnitRecord->candidateFlags & 1) return -1;
        } else {
            if (Unit_AreOnOpposingSides(targetUnit, aiContext->actingUnit) != 0) return -1;
        }
    }
    return 1;
}
