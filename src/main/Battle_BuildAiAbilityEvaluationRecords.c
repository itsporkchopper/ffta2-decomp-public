#include "battle_action.h"
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct { u16 abilityId; u16 pad; u32 w4; } AbilityRow;

extern s32 Ability_IsKindNine(u32);
extern s32 Ability_IsKindTen(u32);
extern s32 Ability_HasPrimeFlintlockOperation(u32);
extern s32 Ability_UsesMapObjectPlacementTargeting(u32);
extern s32 Ability_HasDefendNoDamageOrCounterOperation(u32);
extern s32 Ability_HasEffectOperation0F(u32);
extern s32 Ability_HasOperation0FWithTargetModeNineteen(u32);
extern s32 Battle_BuildAbilityTileList(s32, s32, s32, u32, s32, s32, s32, s32, s32);
extern s32 Ability_IsKindTwo(u32);
extern s32 Ability_IsKindEight(u32);
extern s32 Ability_PassesRestrictedAiAbilityFilter(u32);
extern s32 Battle_CalculateAiAbilityRangeEstimate(void *, void *, u32, s32);

s32 Battle_BuildAiAbilityEvaluationRecords(UnitAiAbilityRecord *evaluationRecordsOut, s32 maxRecordCount, void *actingUnit, u16 weaponId, AbilityRow *abilityRows, s32 abilityRowCount, u16 *evaluationFlagsOut, s32 applyRestrictedAbilityFilter, s32 rangeOffset)
{
    s32 recordCount;
    s32 rangeEstimate;
    u16 evaluationFlags;
    s32 i;
    s32 recordOffset;
    evaluationFlags = 0;
    recordCount = evaluationFlags;
    i = evaluationFlags;
    goto cond;
body:
    if (Ability_IsKindNine(abilityRows[i].abilityId) != 0) evaluationFlags |= 1;
    if (Ability_IsKindTen(abilityRows[i].abilityId) != 0) evaluationFlags |= 2;
    if (Ability_HasPrimeFlintlockOperation(abilityRows[i].abilityId) != 0) evaluationFlags |= 4;
    if (Ability_UsesMapObjectPlacementTargeting(abilityRows[i].abilityId) != 0) evaluationFlags |= 0x20;
    if (Ability_HasDefendNoDamageOrCounterOperation(abilityRows[i].abilityId) != 0) evaluationFlags |= 0x100;
    if (Ability_HasEffectOperation0F(abilityRows[i].abilityId) != 0) {
        if (Ability_HasOperation0FWithTargetModeNineteen(abilityRows[i].abilityId) != 0) {
            if (Battle_BuildAbilityTileList(0, 0, 0, abilityRows[i].abilityId, 0, 0, 0, 0, 0) <= 0) goto next;
        }
        evaluationFlags |= 0x10;
    }
    if (Ability_IsKindTwo(abilityRows[i].abilityId) != 0) evaluationFlags |= 0x40;
    if (Ability_IsKindEight(abilityRows[i].abilityId) != 0) evaluationFlags |= 0x80;
    if (Ability_IsKindNine(abilityRows[i].abilityId) != 0) goto next;
    if (Ability_IsKindTwo(abilityRows[i].abilityId) != 0) goto next;
    if (Ability_IsKindEight(abilityRows[i].abilityId) != 0) goto next;
    if (applyRestrictedAbilityFilter != 0 && Ability_PassesRestrictedAiAbilityFilter(abilityRows[i].abilityId) == 0) goto next;
    recordOffset = recordCount * 0x1c;
    *(AbilityRow *)&((UnitAiAbilityRecord *)((u8 *)evaluationRecordsOut + recordOffset))->abilityId = abilityRows[i];
    ((UnitAiAbilityRecord *)((u8 *)evaluationRecordsOut + recordOffset))->key = abilityRows[i].abilityId;
    rangeEstimate = Battle_CalculateAiAbilityRangeEstimate(actingUnit, weaponId, abilityRows[i].abilityId, rangeOffset);
    if (rangeEstimate > 0xff) rangeEstimate = 0xff;
    if (rangeEstimate < 0) rangeEstimate = 0;
    ((UnitAiAbilityRecord *)((u8 *)evaluationRecordsOut + recordOffset))->rangeEstimate = rangeEstimate;
    if (Ability_HasDefendNoDamageOrCounterOperation(abilityRows[i].abilityId) != 0) ((UnitAiAbilityRecord *)((u8 *)evaluationRecordsOut + recordOffset))->listExclusionMark = 1;
    recordCount++;
next:
    i++;
cond:
    if (i < abilityRowCount && recordCount < maxRecordCount) goto body;
    *evaluationFlagsOut |= evaluationFlags;
    return recordCount;
}
