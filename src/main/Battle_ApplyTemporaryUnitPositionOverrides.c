#include "ability_data.h"
#include "battle_slot.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_common_subs off
typedef struct {
    u32 battleContextAddress, sourceUnit, targetUnit;
    u16 abilityId, reactionCheckAbilityId;
    u8 sourceTileX, sourceTileY, targetTileX, targetTileY;
    u32 effectValueScaleFx12;
    u32 previewMode : 1;
    u32 b1 : 1;
    u32 selfEffectPass : 1;
    u32 retryEligibilityWithClearedUnitFlags : 1;
    u32 initialEligibilityAndHitChanceOverride : 1;
} PositionOverrideCalculationInputView;
typedef struct TemporaryUnitPositionOverrideRecordView { struct TemporaryUnitPositionOverrideRecordView *next; struct TemporaryUnitPositionOverrideRecordView *prev; s32 useCount; u32 pad2; u32 originalUnit; u32 replacementUnit; u8 savedOriginalTileX, savedOriginalTileY, savedReplacementTileX, savedReplacementTileY; } TemporaryUnitPositionOverrideRecordView;
typedef struct { TemporaryUnitPositionOverrideRecordView records[6]; TemporaryUnitPositionOverrideRecordView *activeRecordHead; } TemporaryUnitPositionOverrideWorkspace;
extern void MI_CpuFill8(void *, u32, u32);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern u32 Unit_FindAtTile(u32, u32);
extern s32 Unit_TestFlag(u32, u32);
extern s32 Battle_CalculateAbilityEffectResults(void *, void *);
extern u32 BattleResult_GetOutcomeFlags(void *, s32);
extern u32 Unit_GetReciprocalFlagRelationPartner(u32);
extern TemporaryUnitPositionOverrideRecordView *Battle_FindUnusedUnitPositionOverrideRecord(void *);
extern TemporaryUnitPositionOverrideRecordView *List_Append(TemporaryUnitPositionOverrideRecordView *, TemporaryUnitPositionOverrideRecordView *);
extern u8 *Unit_GetProperty(u32, u32);

void Battle_ApplyTemporaryUnitPositionOverrides(u32 battleContextAddress, TemporaryUnitPositionOverrideWorkspace *overrideWorkspace, u32 sourceUnit, u8 *targetTileCoordinates, s32 targetTileCount, u16 abilityId)
{
    u8 effectResultBuffer[0xb0];
    PositionOverrideCalculationInputView calculationInputs;
    u32 r9;
    u32 originalUnit;
    s32 targetTileIndex;
    u8 *tileCoordinates = targetTileCoordinates;
    u32 actingUnit = sourceUnit;
    TemporaryUnitPositionOverrideWorkspace *workspace = overrideWorkspace;
    u32 r10;
    TemporaryUnitPositionOverrideRecordView *overrideRecord;
    u8 sourceTileX;
    u8 sourceTileY;
    s32 effectResultCount;
    u32 outcomeFlags;
    BattleSlot *battleSlot;

    MI_CpuFill8(workspace, 0, 0xac);
    if (AbilityData_GetRecord(abilityId)->flags.bits.appliesTemporaryPositionOverrides == 0) return;
    sourceTileX = (u8)Unit_GetBattleSlotProperty(actingUnit, 0x2e);
    sourceTileY = (u8)Unit_GetBattleSlotProperty(actingUnit, 0x2f);
    targetTileIndex = 0;
    goto cond;
body:
    originalUnit = Unit_FindAtTile(tileCoordinates[targetTileIndex * 2], (tileCoordinates + targetTileIndex * 2)[1]);
    if (originalUnit == 0) goto next;
    if (Unit_TestFlag(originalUnit, 0x14) == 0) goto next;
    r10 = (tileCoordinates + targetTileIndex * 2)[1];
    r9 = tileCoordinates[targetTileIndex * 2];
    MI_CpuFill8(&calculationInputs, 0, 0x1c);
    calculationInputs.battleContextAddress = battleContextAddress;
    calculationInputs.previewMode = 1;
    calculationInputs.b1 = 0;
    calculationInputs.selfEffectPass = 0;
    calculationInputs.retryEligibilityWithClearedUnitFlags = 0;
    calculationInputs.targetTileX = r9;
    calculationInputs.targetTileY = r10;
    calculationInputs.sourceUnit = actingUnit;
    calculationInputs.targetUnit = originalUnit;
    calculationInputs.abilityId = abilityId;
    calculationInputs.sourceTileX = sourceTileX;
    calculationInputs.initialEligibilityAndHitChanceOverride = 0;
    calculationInputs.sourceTileY = sourceTileY;
    calculationInputs.effectValueScaleFx12 = 0x1000;
    calculationInputs.reactionCheckAbilityId = abilityId;
    MI_CpuFill8(effectResultBuffer, 0, 0xb0);
    effectResultCount = Battle_CalculateAbilityEffectResults(effectResultBuffer, &calculationInputs);
    if (effectResultCount == 0) goto next;
    outcomeFlags = BattleResult_GetOutcomeFlags(effectResultBuffer, effectResultCount);
    r9 = outcomeFlags & 7;
    if ((outcomeFlags & 0x40) == 0) {
        if (r9 == 2 || r9 == 0) goto next;
    }
    r10 = Unit_GetReciprocalFlagRelationPartner(originalUnit);
    if (r10 == actingUnit) goto next;
    overrideRecord = Battle_FindUnusedUnitPositionOverrideRecord(workspace);
    if (overrideRecord == 0) goto next;
    overrideRecord->useCount++;
    workspace->activeRecordHead = List_Append(workspace->activeRecordHead, overrideRecord);
    overrideRecord->originalUnit = originalUnit;
    overrideRecord->replacementUnit = r10;
    overrideRecord->savedOriginalTileX = Unit_GetBattleSlotProperty(originalUnit, 0x2e);
    overrideRecord->savedOriginalTileY = Unit_GetBattleSlotProperty(originalUnit, 0x2f);
    overrideRecord->savedReplacementTileX = Unit_GetBattleSlotProperty(r10, 0x2e);
    overrideRecord->savedReplacementTileY = Unit_GetBattleSlotProperty(r10, 0x2f);
    battleSlot = (BattleSlot *)Unit_GetProperty(originalUnit, 1);
    battleSlot->tileX = 0xff;
    battleSlot->tileY = 0xff;
    battleSlot = (BattleSlot *)Unit_GetProperty(r10, 1);
    battleSlot->tileX = overrideRecord->savedOriginalTileX;
    battleSlot->tileY = overrideRecord->savedOriginalTileY;
next:
    targetTileIndex++;
cond:
    if (targetTileIndex < targetTileCount) goto body;
}
