#include "types.h"
typedef struct {
    u8 targetTileX, targetTileY;
    u16 b0 : 1; u16 reflectionDisabled : 1; u16 b2 : 1; u16 commandId : 5;
    u16 b8 : 1; u16 tileDisplacementRequested : 1; u16 reusePreviousActionTargets : 1; u16 b11 : 1; u16 b12 : 1; u16 b13 : 1; u16 b14 : 1; u16 b15 : 1;
    u32 placementUnitOverride; u32 actingUnitOverride; u32 abilityId; u32 abilityArgument;
    u8 selectionKind; u8 pad15[3]; union { u32 word; u16 half; } selectionArgument;
} ActionResolutionCommandView;
typedef struct {
    u8 pad0[0x10]; ActionResolutionCommandView actionDescriptor;
    u16 actionResultFlags; u16 primaryWeaponId; u16 reactionAbilityId; u16 actorStateAnimationId; u8 facingDirection; u8 actionPresentationMode; u16 f36; u32 actingUnit;
} BattleActionResultPrefix;
typedef struct {
    u8 pad0[0x10]; u32 unit; u32 positionOverrideOriginalUnit; u16 stateAnimationId;
    u8 presentationCount : 4; u8 n_hi : 4; u8 facingDirection : 4; u8 itemArcActive : 1; u8 relocationDestinationPresent : 1; u8 reflectionRequested : 1; u8 b7 : 1;
    u32 itemArcWorkspaceWords[17];
    union {
        struct { u32 outcomeFlags; u16 presentationFlags; u16 weaponId; u16 valueCountAndFlags; u16 presentationAnimationId; u8 pad[0x2c]; } presentations[5];
        struct { u8 pad[0x114]; u8 resultTileX; u8 resultTileY; u8 pad176[2]; } tail;
    } u;
    u8 targetTileX; u8 targetTileY;
} BattleUnitResultView;
typedef struct {
    u32 battleContext; u32 sourceUnit; u32 targetUnit; u16 abilityId; u16 reactionCheckAbilityId; u8 sourceTileX, sourceTileY; s8 targetTileX, targetTileY; s32 effectValueScaleFx12;
    u32 previewMode : 1; u32 f1 : 1; u32 selfEffectPass : 1; u32 allowEligibilityRetry : 1; u32 eligibilityOverrideUntilOutcome : 1; u32 entryScriptHookDisabled : 1; u32 allowFailedEligibility : 1; u32 f7 : 1; u32 f8 : 1;
} BattleAbilityEffectCalculationInput;
typedef struct { u32 outcomeFlags; u32 hitChancePercent; u32 effectValue; u8 pad[0x20]; } ActionResolutionEffectResultView;
typedef struct { u8 pad[0x20]; u32 pad0 : 1; u32 allowsSelfTarget : 1; u32 pad2 : 5; u32 reflectable : 1; u32 pad8 : 3; u32 temporaryPositionOverridesEnabled : 1; u32 pad12 : 9; u32 additionalWeaponPassEnabled : 1; } ActionResolutionAbilityRecordPrefixView;
typedef struct { u32 pad; u32 f4; u32 f8; u32 fc; u32 unit; } PreviousActionUnitEntryPrefixView;
typedef struct { u32 itemArcWorkspaceWords[17]; } ItemArcWorkspaceWordsView;
typedef struct { u32 controlPointWords[4]; } ItemArcControlPointStorageView;
typedef struct { u8 pad[0xc]; u32 stateChangeRecordHead; } O8;

extern void MI_CpuFill8(void *, u32, u32);
extern BattleActionResultPrefix *Battle_AppendActionResultNode(u32);
extern void Unit_SetFlag(u32, u32, u32);
extern void Battle_ConfigureAbilityCalculationFlags(u8 *, u32, s32, s32, s32, u16);
extern u32 Unit_GetBattleSlotProperty(u32, s32);
extern u32 Unit_GetProperty(u32, u32);
extern u8 Dir_FromDelta(s32, s32);
extern void Unit_SetBattleDirectionIfAllowed(u32, s32);
extern u16 Unit_GetNthWeapon(u32, s32);
extern s32 Battle_HasWeaponAttackAreaExpansion(u32, u32, u32);
extern u16 Unit_GetStateAnimationId(u32);
extern u16 Ability_GetInventoryItemId(u32);
extern void Inventory_AdjustQuantity(u32, s32);
extern void SaveData_AdjustBoundedIntCounter(s32);
extern s32 Battle_CollectUnitFootprintTargetTiles(void *, u32, s32, s32, s32);
extern s32 Battle_BuildAbilityTileList(void *, u32, u32, u32, u32, s32, s32, s32, s32);
extern u32 Battle_GetPreviousActionResultNode(u32, BattleActionResultPrefix *);
extern s32 Battle_CountActionUnitEntries(u32);
extern u8 *Mem_AllocHeap5(s32);
extern PreviousActionUnitEntryPrefixView *Battle_GetActionUnitEntryByIndex(u32, s32);
extern s32 Ability_HasBeyondUnitRelocationOperation(u16);
extern void Dir_ShufflePositions(u8 *, s32);
extern s32 Battle_FindEligibleAbilityTargetTile(u32, u8 *, u8 *, s32, u8 *, u16);
extern s32 Ability_UsesRandomUnitTargetSelection(u16);
extern u32 Unit_FindAtTile(u32, u32);
extern s32 Battle_GetAbilityTargetResultClass(u8 *, u32, u32, u32);
extern s32 Battle_ApplyAbilityResourceCost(u8 *, ActionResolutionCommandView *, BattleActionResultPrefix *, s32, s32);
extern s32 Battle_CalculateAbilityEffectResults(ActionResolutionEffectResultView *, BattleAbilityEffectCalculationInput *);
extern void Battle_AppendResultNotifications(u32, ActionResolutionEffectResultView *, s32, u32, u32);
extern void Mem_Free(void *);
extern u16 Battle_SelectRandomReplacementAbilityId(void);
extern s32 Ability_UsesTileItemCollectionEffect(u16);
extern u32 BattleMapObject_SelectTileItemAndRequestInventoryIncrement(u8 *, u32, u32, u32);
extern void Battle_ApplyTemporaryUnitPositionOverrides(u8 *, void *, u32, u8 *, s32, u32);
extern void Battle_ReleaseActionResultNode(u32, BattleActionResultPrefix *);
extern s32 abs(s32);
extern s32 Battle_FindFirstResultUnitSlot(u32, void *);
extern s32 Battle_FindNextResultUnitSlot(u32, s32, void *);
extern u32 Battle_GetUnitTableEntry(s32);
extern s32 Unit_FootprintContainsTile(u32, u32, u8, u8, u8);
extern s32 BattleResult_HasUnitOutsideReflectionFollowup(BattleActionResultPrefix *, u32);
extern s32 Battle_UsesItemArcTargetResolution(u32, u32);
extern void BattleVisual_TryBuildItemArcBetweenUnits(u32, u32, u32, void *);
extern u32 Battle_FindPositionOverrideOriginalUnit(void *, u32);
extern s32 Unit_CanReflectAbilities(u32);
extern s32 Unit_IgnoresAbilityReflection(u32);
extern u32 Unit_GetAbilityResultAnimationId(u32, u32);
extern u32 Unit_GetAbilityEmptyResultAnimationId(u32, u32);
extern s32 Unit_TestStateFlagOne(u32);
extern s32 Unit_TestFlagSafe(u32, s32);
extern s32 Battle_CheckReactionAbilityFromUnitFlags(u32, u32, u32, u32, s8, s8, u16, u16 *);
extern s32 BattleResult_HasValueDoublingRollOutcome(ActionResolutionEffectResultView *, s32);
extern s32 BattleResult_HasUnitSelfEffectFollowupRequest(ActionResolutionEffectResultView *, s32);
extern s32 BattleResult_HasEquipmentRecoveryUse(ActionResolutionEffectResultView *, s32);
extern s32 BattleResult_HasFadeOutRequest(ActionResolutionEffectResultView *, s32);
extern s32 BattleResult_HasDropQueryOverride(ActionResolutionEffectResultView *, s32);
extern s32 BattleResult_HasTileDisplacementRequest(ActionResolutionEffectResultView *, s32);
extern s32 BattleResult_HasUnitPlacementRequest(ActionResolutionEffectResultView *, s32);
extern void Unit_RecordAbilityFiveOutcome(u32, u32);
extern BattleUnitResultView *Battle_AppendUnitResultNode(BattleActionResultPrefix *, u32, u32);
extern s32 Unit_HaveDifferentUnitFlagsBit0(u32, u32);
extern ActionResolutionAbilityRecordPrefixView *AbilityData_GetRecord(u32);
extern void Unit_RecordAbilityReflection(u32);
extern void Unit_RecordAiOutcomeAdjustmentRequest(u32);
extern void Unit_ClearRecordedAbilityReflection(u32);
extern void BattleResult_BuildUnitPresentation(u8 *, void *, ActionResolutionEffectResultView *, s32, u32, u32, u32, u32, u32, u32, u32, u32, u32, void *, u32);
extern s32 BattleResult_HasSecondaryPresentationPhase(ActionResolutionEffectResultView *, s32);
extern s32 BattleResult_GetOutcomeFlags(ActionResolutionEffectResultView *, s32);
extern s32 BattleResult_HasRandomRelocationRequest(ActionResolutionEffectResultView *, s32);
extern s32 BattleResult_HasBeyondUnitRelocationRequest(ActionResolutionEffectResultView *, s32);
extern s32 BattleResult_HasNearbyRelocationRequest(ActionResolutionEffectResultView *, s32);
extern s32 Battle_FindTraversableTileBeyondUnit(u32, u32, u8 *, u8 *);
extern void Battle_ChooseRandomTraversableDestination(u32, u32, u32, u8 *, u8 *);
extern void Battle_FindNearbyTraversableUnitDestination(u32, u32, u32, u32, u8 *, u8 *);
extern void Battle_QueueUnitTileInteractions(u8 *, void *, u32);
extern BattleUnitResultView *Battle_ResolveSelfAbilityEffects(ActionResolutionEffectResultView *, u32, u8 *, ActionResolutionCommandView *, BattleActionResultPrefix *, u8, u8, u8, u8, s32, s32, void *);
extern s32 BattleResult_HasNonemptyUnitPresentations(BattleUnitResultView *);
extern s32 Battle_TryDisplaceUnitAndApplyHeightChangeEffects(u8 *, u8, u8, u32, u32, u32, BattleUnitResultView *, void *, s32, u32, s32, s32, void *);
extern void Battle_AppendUnitStateChangeRecord(u32, s32, s32, s32, s32, s32, s32, void *);
extern s32 Ability_UsesCurrentUnitFlagsForReactionCheck(u16);
extern s32 Ability_IsAllowedForFallbackReaction(u16);
extern s32 BattleResult_SumPresentationValueChanges(BattleUnitResultView *, s16 *);
extern s32 Unit_TestFlag(u32, s32);
extern void Battle_QueueUnitFollowupAction(void *, u32, u32, u32, u32, u32, s32);
extern void BattleResult_SetAllPresentationAnimationIds(BattleUnitResultView *, u32);
extern void Dir_GetDelta(u32, u8 *, u8 *);
extern u8 *Mem_AllocHeap5Tail(u32);
extern u32 List_Append(u32, void *);
extern s32 Ability_UsesTargetModeEighteen(u16);
extern u32 Dir_FindConfiguredPositionGroup(u8 *);
extern u32 Dir_GetConfiguredPositionGroupFlagId(u32);
extern void SaveData_SetFlag(u32, s32);
extern s32 Ability_HasEffectOperation0F(u16);
extern s32 Battle_HasUnitPlacementCapacity(s32);
extern u8 Battle_GetDirectionToFilteredUnitCentroid(s32, u32, u32);
extern s32 EventScript_ResolvePlacementTemplateIndex(s32);
extern s32 Unit_FindOrCreateFromEventTemplate(u32, u32, u32, u32, s32);
extern void Battle_SetUnitReadinessToOneHundred(s32);
extern s32 MenuGraphics_AppendUnitResourceLoad(s32);
extern void UnitActor_SetVisibleByUnit(s32, s32);
extern void UnitActor_SetAlphaByUnit(s32, s32);
extern s32 Ability_HasEffectType2A(u16);
extern s32 UnitList_CollectUnitsWithUnsetTilePosition(u32 *, s32);
extern s32 Ability_UsesUnitCenteredPlacementTiles(u16);
extern void Map_GetTileDimensions(u8 *, u8 *);
extern s32 Battle_CollectUnitCenteredDiamondTiles(u32, u8 *);
extern s32 Battle_SelectUnitsForFreeTiles(u32 *, s32, u8 *, s32);
extern s32 Unit_IsTileTraversable(u32, s32, s32);
extern u32 Rand_NextU32(u32);
extern u32 UnitActor_GetOrCreateDefault(u8 *, u32);
extern void UnitActor_SetAlpha(u32, u32);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *, u32);
extern u8 *Battle_GetContext(void);
extern s32 BattleScript_CallUnitOutcomeHook(u8 *, u32);
extern s32 Ability_UsesContiguousTargetDisplacement(u16);
extern void Battle_RestoreTemporaryUnitPositions(void *);
extern void Battle_MoveDisplacementMarksToFinalUnitResults(BattleActionResultPrefix *);
extern s32 Battle_ProcessQueuedUnitTileInteractions(u32, u8 *, void *, s32);

#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
static inline s32 flg(u32 unit, u32 flagMask)
{
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

#define G32(o) (*(u32 *)(battleContext + (o)))
#define G8(o) (*(u8 *)(battleContext + (o)))

u32 Battle_ResolveActionResults(u32 resultListOwner, u8 *battleContextInput, ActionResolutionCommandView *actionDescriptorInput, u32 initiatingUnit, u8 sourceTileX, u8 sourceTileY, u16 reactionAbilityId, s32 previewMode, void *resultWorkContext, s32 p9, s32 firstTargetOverrideEnabled, s32 p11, s32 effectValueScaleFx12, s32 p13)
{
    BattleActionResultPrefix *actionResultNode;
    BattleUnitResultView *unitResultNode;
    u32 r6;
    s32 r7;
    s32 k3;
    u16 abilityId;
    ActionResolutionCommandView *actionDescriptor = actionDescriptorInput;
    ActionResolutionEffectResultView *effectResults;
    u8 *battleContext = battleContextInput;
    ActionResolutionEffectResultView effectResultBuffer[4];
    s32 r5;
    u8 positionOverrideWorkspace[0xac];
    ItemArcWorkspaceWordsView itemArcWorkspace;
    ActionResolutionEffectResultView placementEffectResults[4];
    u8 footprintTileBuffer[12];
    BattleAbilityEffectCalculationInput primaryCalculationInputs;
    BattleAbilityEffectCalculationInput secondaryWeaponCalculationInputs;
    u32 placementUnits[12];
    BattleAbilityEffectCalculationInput untargetedCalculationInputs;
    BattleAbilityEffectCalculationInput selfReactionCalculationInputs;
    BattleAbilityEffectCalculationInput placementCalculationInputs;
    typedef struct { u8 tileX, tileY; } TileCoordinateBytePair;
    struct { u8 mapHeightTiles; u8 mapWidthTiles; s8 reverseDirectionY; s8 reverseDirectionX; u8 nearbyDestinationTileY; u8 nearbyDestinationTileX; u8 relocationDestinationTileY; u8 relocationDestinationTileX; s16 secondValueChannelTotal; u16 reactionAbilityId; u16 preEffectReactionAbilityId; u16 pad142; s32 primaryOutcomeFlags; s32 secondaryWeaponOutcomeFlags; } resolutionWorkspace;
    ActionResolutionAbilityRecordPrefixView *abilityRecord; u8 *targetTiles; u8 *currentTargetTile; BattleUnitResultView *nextPresentationView;
    s32 targetTileCount; s32 targetTileIndex; s32 resultUnitSlot; s32 selfEffectsProcessed; s32 eligibilityRetryRequested; s32 dropQueryOverrideRequested; s32 hasValueDoublingRollOutcome; s32 resourceCostMagnitude;
    u32 resolutionStatusFlags; BattleUnitResultView *selfEffectResultNode; s32 preEffectReactionEligible; s32 resourceValueBeforeCost; u32 resultAnimationId; u32 emptyResultAnimationId; u32 pendingReflectionUnit; s32 tileDisplacementRequested; u8 targetUnitTileX; u8 targetUnitTileY;
    s32 itemArcResolutionActive; s32 sameUnitSelfEffectRequested; s32 equipmentRecoveryUseRecorded; s32 reflectionRequested; s32 fadeOutRequested; u32 positionOverrideOriginalUnit; s32 targetResultClass; s32 outcomeHookRequested;
    s32 placementUnitCount; u8 *placementUnitSlot; u32 secondaryWeaponSourceUnit; u16 selfReactionAbilityId; u32 previousActionResultNode; s32 primaryEligibilityOverride; s32 secondaryEligibilityOverride; s32 s38; s32 s34;
    s32 previousActionEntryIndex;
    u32 calculationResultCount;

    MI_CpuFill8(positionOverrideWorkspace, 0, 0xac);
    resolutionStatusFlags = 0;
    selfEffectResultNode = 0;
    actionResultNode = Battle_AppendActionResultNode(resultListOwner);
    actionResultNode->reactionAbilityId = reactionAbilityId;
    actionResultNode->actionResultFlags = 0;
    if (actionDescriptor->b12) actionResultNode->actionResultFlags |= 0x40;
    actionResultNode->actionPresentationMode = 0;
    if (previewMode == 0 && initiatingUnit != 0) Unit_SetFlag(initiatingUnit, 0xe, 0);
    Battle_ConfigureAbilityCalculationFlags(battleContext, initiatingUnit, actionDescriptor->b13, p9, p13, (u16)actionDescriptor->abilityId);
    if (p9 != 0) actionResultNode->actionResultFlags |= 1;
    if (p11 != 0) actionResultNode->actionResultFlags |= 4;
    actionResultNode->actionDescriptor = *actionDescriptor;
    if (actionDescriptor->actingUnitOverride == 0) {
        actionResultNode->actingUnit = initiatingUnit;
    } else {
        s32 overrideUnitTileX;
        s32 overrideUnitTileY;
        actionResultNode->actingUnit = actionDescriptor->actingUnitOverride;
        overrideUnitTileX = (u8)Unit_GetBattleSlotProperty(actionResultNode->actingUnit, 0x2e);
        overrideUnitTileY = (u8)Unit_GetBattleSlotProperty(actionResultNode->actingUnit, 0x2f);
        Unit_SetBattleDirectionIfAllowed(initiatingUnit, Dir_FromDelta((s8)((s8)overrideUnitTileX - (s8)sourceTileX), (s8)((s8)overrideUnitTileY - (s8)sourceTileY)));
        sourceTileX = overrideUnitTileX;
        sourceTileY = overrideUnitTileY;
    }
    actionResultNode->primaryWeaponId = Unit_GetNthWeapon(actionResultNode->actingUnit, 0);
    if (Battle_HasWeaponAttackAreaExpansion(initiatingUnit, (u16)actionDescriptor->abilityId, actionResultNode->primaryWeaponId) != 0) actionResultNode->actionResultFlags |= 0x20;
    actionResultNode->actorStateAnimationId = Unit_GetStateAnimationId(actionResultNode->actingUnit);
    if (previewMode == 0 && !flg(actionResultNode->actingUnit, 0x10)) {
        u32 resourceChargeUnit = actionResultNode->actingUnit;
        s32 consumeActionResources = 0;
        s32 f7 = 0;
        if (!flg(resourceChargeUnit, 1)) {
            if (!flg(resourceChargeUnit, 4)) f7 = 1;
        }
        if (f7 != 0) {
            if (!flg(resourceChargeUnit, 0x20)) consumeActionResources = 1;
        }
        if (consumeActionResources != 0) {
            if (Ability_GetInventoryItemId(actionDescriptor->abilityId) != 0) {
                Inventory_AdjustQuantity(Ability_GetInventoryItemId(actionDescriptor->abilityId), -1);
            } else if (actionDescriptor->selectionKind == 6) {
                Inventory_AdjustQuantity(actionDescriptor->selectionArgument.half, -1);
            }
            if (actionDescriptor->selectionKind == 7) SaveData_AdjustBoundedIntCounter(-(s32)actionDescriptor->selectionArgument.word);
        }
    }
    r5 = actionDescriptor->targetTileX;
    r6 = actionDescriptor->targetTileY;
    if (actionDescriptor->commandId == 0xc || flg(actionResultNode->actingUnit, 0x20) || actionDescriptor->b11) {
        actionResultNode->actionPresentationMode = 5;
        actionResultNode->facingDirection = Unit_GetBattleSlotProperty(actionResultNode->actingUnit, 0x30);
        if (actionDescriptor->b11) actionResultNode->actionPresentationMode = 6;
    } else {
        if (actionDescriptor->commandId != 0) {
            if (Battle_CollectUnitFootprintTargetTiles(footprintTileBuffer, actionResultNode->actingUnit, sourceTileX, sourceTileY, actionDescriptor->commandId) != 0) {
                r5 = footprintTileBuffer[0];
                r6 = footprintTileBuffer[1];
            }
        }
    }
    if (r5 == sourceTileX && r6 == sourceTileY) {
        actionResultNode->facingDirection = Unit_GetBattleSlotProperty(actionResultNode->actingUnit, 0x30);
    } else {
        actionResultNode->facingDirection = Dir_FromDelta((s16)(r5 - sourceTileX), (s16)(r6 - sourceTileY));
    }
    if (previewMode == 0) Unit_SetBattleDirectionIfAllowed(actionResultNode->actingUnit, actionResultNode->facingDirection);
    eligibilityRetryRequested = 0;
    if (p13 != 0) {
        actionResultNode->actionPresentationMode = 7;
        actionResultNode->actionDescriptor.abilityId = 0x31f;
        actionResultNode->actionDescriptor.abilityArgument = eligibilityRetryRequested;
        eligibilityRetryRequested = 1;
    }
    abilityId = (u16)actionResultNode->actionDescriptor.abilityId;
    abilityRecord = AbilityData_GetRecord(abilityId);
    if ((actionDescriptor->commandId == 4 && Battle_GetPreviousActionResultNode(resultListOwner, actionResultNode) != 0) || actionDescriptor->reusePreviousActionTargets) {
        targetTileCount = Battle_CountActionUnitEntries(Battle_GetPreviousActionResultNode(resultListOwner, actionResultNode));
        eligibilityRetryRequested = 1;
    } else if (actionDescriptor->commandId != 0 && actionDescriptor->commandId != 0xc) {
        targetTileCount = Battle_CollectUnitFootprintTargetTiles(0, actionResultNode->actingUnit, sourceTileX, sourceTileY, actionDescriptor->commandId);
    } else {
        targetTileCount = Battle_BuildAbilityTileList(0, actionResultNode->actingUnit, actionResultNode->primaryWeaponId, (u16)actionDescriptor->abilityId, (actionDescriptor->b11 ? 0x20 : 0) | 1, sourceTileX, sourceTileY, (s8)actionResultNode->actionDescriptor.targetTileX, (s8)actionResultNode->actionDescriptor.targetTileY);
    }
    targetTiles = Mem_AllocHeap5(targetTileCount << 1);
    if ((actionDescriptor->commandId == 4 && Battle_GetPreviousActionResultNode(resultListOwner, actionResultNode) != 0) || actionDescriptor->reusePreviousActionTargets) {
        previousActionResultNode = Battle_GetPreviousActionResultNode(resultListOwner, actionResultNode);
        previousActionEntryIndex = 0;
        goto c77b14;
    b77ad4:
        {
            PreviousActionUnitEntryPrefixView *previousActionUnitEntry = Battle_GetActionUnitEntryByIndex(previousActionResultNode, previousActionEntryIndex);
            ((TileCoordinateBytePair *)targetTiles)[previousActionEntryIndex].tileX = Unit_GetBattleSlotProperty(previousActionUnitEntry->unit, 0x2e);
            ((TileCoordinateBytePair *)targetTiles)[previousActionEntryIndex].tileY = Unit_GetBattleSlotProperty(previousActionUnitEntry->unit, 0x2f);
        }
        previousActionEntryIndex++;
    c77b14:
        if (previousActionEntryIndex < targetTileCount) goto b77ad4;
    } else if (actionDescriptor->commandId != 0 && actionDescriptor->commandId != 0xc) {
        Battle_CollectUnitFootprintTargetTiles(targetTiles, actionResultNode->actingUnit, sourceTileX, sourceTileY, actionDescriptor->commandId);
    } else {
        Battle_BuildAbilityTileList(targetTiles, actionResultNode->actingUnit, actionResultNode->primaryWeaponId, (u16)actionDescriptor->abilityId, (actionDescriptor->b11 ? 0x20 : 0) | 1, sourceTileX, sourceTileY, (s8)actionResultNode->actionDescriptor.targetTileX, (s8)actionResultNode->actionDescriptor.targetTileY);
    }
    if (Ability_HasBeyondUnitRelocationOperation((u16)actionDescriptor->abilityId) != 0) {
        Dir_ShufflePositions(targetTiles, targetTileCount);
        targetTileCount = Battle_FindEligibleAbilityTargetTile(actionResultNode->actingUnit, targetTiles, targetTiles, targetTileCount, battleContext, (u16)actionDescriptor->abilityId);
    }
    if (firstTargetOverrideEnabled != 0) {
        if (targetTileCount > 0) targetTileCount = 1;
    } else if (previewMode == 0 && Ability_UsesRandomUnitTargetSelection((u16)actionDescriptor->abilityId) != 0) {
        Dir_ShufflePositions(targetTiles, targetTileCount);
        r5 = 0;
        goto c77ca8;
    b77c50:
        {
            u32 candidateTargetUnit = Unit_FindAtTile(((TileCoordinateBytePair *)targetTiles)[r5].tileX, ((TileCoordinateBytePair *)targetTiles)[r5].tileY);
            if (candidateTargetUnit != 0 && Battle_GetAbilityTargetResultClass(battleContext, abilityId, actionResultNode->actingUnit, candidateTargetUnit) != 0) {
                *(TileCoordinateBytePair *)targetTiles = ((TileCoordinateBytePair *)targetTiles)[r5];
                goto d77cb4;
            }
        }
        r5++;
    c77ca8:
        if (r5 < targetTileCount) goto b77c50;
    d77cb4:
        targetTileCount = 1;
    }
    selfEffectsProcessed = 0;
    currentTargetTile = targetTiles;
    if (actionDescriptor->commandId == 4) {
        previousActionResultNode = Battle_GetPreviousActionResultNode(resultListOwner, actionResultNode);
    } else if (p13 == 0) {
        previousActionResultNode = selfEffectsProcessed;
    } else {
        previousActionResultNode = Battle_GetPreviousActionResultNode(resultListOwner, actionResultNode);
    }
    if (Battle_GetAbilityTargetResultClass(battleContext, (u16)actionDescriptor->abilityId, initiatingUnit, 0) == 3) {
        u16 untargetedAbilityId;
        u32 untargetedSourceUnit;
        s32 untargetedTargetTileX;
        s32 untargetedTargetTileY;
        s32 untargetedResultIndex;
        Battle_ApplyAbilityResourceCost(battleContext, actionDescriptor, actionResultNode, p13, previewMode);
        untargetedAbilityId = (u16)actionResultNode->actionDescriptor.abilityId;
        untargetedTargetTileY = actionResultNode->actionDescriptor.targetTileY;
        untargetedTargetTileX = actionResultNode->actionDescriptor.targetTileX;
        untargetedSourceUnit = actionResultNode->actingUnit;
        MI_CpuFill8(&untargetedCalculationInputs, 0, 0x1c);
        untargetedCalculationInputs.sourceUnit = untargetedSourceUnit;
        untargetedCalculationInputs.sourceTileX = sourceTileX;
        untargetedCalculationInputs.sourceTileY = sourceTileY;
        untargetedCalculationInputs.targetTileX = untargetedTargetTileX;
        untargetedCalculationInputs.targetTileY = untargetedTargetTileY;
        untargetedCalculationInputs.effectValueScaleFx12 = effectValueScaleFx12;
        untargetedCalculationInputs.targetUnit = 0;
        untargetedCalculationInputs.previewMode = previewMode;
        untargetedCalculationInputs.f1 = 1;
        untargetedCalculationInputs.selfEffectPass = 0;
        untargetedCalculationInputs.allowEligibilityRetry = 0;
        untargetedCalculationInputs.eligibilityOverrideUntilOutcome = 0;
        untargetedCalculationInputs.battleContext = (u32)battleContext;
        untargetedCalculationInputs.abilityId = untargetedAbilityId;
        untargetedCalculationInputs.reactionCheckAbilityId = untargetedAbilityId;
        calculationResultCount = Battle_CalculateAbilityEffectResults(effectResultBuffer, &untargetedCalculationInputs);
        actionResultNode->actionPresentationMode = 0xb;
        untargetedResultIndex = 0;
        goto c77e38;
    b77e14:
        if (effectResultBuffer[untargetedResultIndex].outcomeFlags & 0x40000) {
            actionResultNode->f36 = effectResultBuffer[untargetedResultIndex].effectValue | (G32(0xc4f0) << 8);
        }
        untargetedResultIndex++;
    c77e38:
        if (untargetedResultIndex < (s32)calculationResultCount) goto b77e14;
        Battle_AppendResultNotifications(resultListOwner, effectResultBuffer, calculationResultCount, actionResultNode->actingUnit, 0);
        Mem_Free(targetTiles);
        return 0;
    }
    if (actionResultNode->actionDescriptor.abilityId == 0x15f) {
        actionResultNode->f36 = Battle_SelectRandomReplacementAbilityId();
        actionResultNode->actionResultFlags |= 0x10;
        abilityId = actionResultNode->f36;
    }
    if (Ability_UsesTileItemCollectionEffect((u16)actionResultNode->actionDescriptor.abilityId) != 0) {
        MI_CpuFill8(effectResultBuffer, 0, 0xb0);
        Battle_ApplyAbilityResourceCost(battleContext, actionDescriptor, actionResultNode, p13, previewMode);
        effectResultBuffer[0].effectValue = BattleMapObject_SelectTileItemAndRequestInventoryIncrement(battleContext + 0xc728, actionDescriptor->targetTileX, actionDescriptor->targetTileY, actionResultNode->actingUnit);
        effectResultBuffer[0].outcomeFlags = 0x40;
        Battle_AppendResultNotifications(resultListOwner, effectResultBuffer, 1, actionResultNode->actingUnit, 0);
        actionResultNode->actionPresentationMode = 0xa;
        Mem_Free(targetTiles);
        return 0;
    }
    if (actionDescriptor->commandId == 0 && abilityRecord->temporaryPositionOverridesEnabled != 0) {
        Battle_ApplyTemporaryUnitPositionOverrides(battleContext, positionOverrideWorkspace, actionResultNode->actingUnit, targetTiles, targetTileCount, abilityId);
    }
    resourceValueBeforeCost = Battle_ApplyAbilityResourceCost(battleContext, actionDescriptor, actionResultNode, p13, previewMode);
    if (resourceValueBeforeCost < 0) {
        Battle_ReleaseActionResultNode(resultListOwner, actionResultNode);
        Mem_Free(targetTiles);
        return 0;
    }
    resourceCostMagnitude = (s16)abs(resourceValueBeforeCost - Unit_GetProperty(actionResultNode->actingUnit, 0x1f));
    targetTileIndex = 0;
    goto c79aa0;
b77ff8:
    dropQueryOverrideRequested = 0;
    r6 = -1;
    pendingReflectionUnit = 0;
    resultUnitSlot = Battle_FindFirstResultUnitSlot(previousActionResultNode, positionOverrideWorkspace);
    effectResults = effectResultBuffer;
    goto c79a70;
b780e8:
    r5 = 0;
    if (pendingReflectionUnit == 0) {
        r6 = Battle_GetUnitTableEntry(resultUnitSlot);
        if (flg(r6, 0x20)) goto n79a58;
        if (r6 == actionResultNode->actingUnit && p13 == 0 && !actionDescriptor->b11 && Battle_HasWeaponAttackAreaExpansion(actionResultNode->actingUnit, (u16)actionDescriptor->abilityId, actionResultNode->primaryWeaponId) == 0
             && abilityRecord->allowsSelfTarget == 0 && firstTargetOverrideEnabled == 0 && !actionDescriptor->b8 && !actionDescriptor->b15) goto n79a58;
        targetUnitTileX = (u8)Unit_GetBattleSlotProperty(r6, 0x2e);
        targetUnitTileY = (u8)Unit_GetBattleSlotProperty(r6, 0x2f);
        if (Unit_FootprintContainsTile(r6, targetUnitTileX, targetUnitTileY, currentTargetTile[0], currentTargetTile[1]) == 0) goto n79a58;
        if (BattleResult_HasUnitOutsideReflectionFollowup(actionResultNode, r6) != 0) goto n79a58;
    } else {
        resultUnitSlot = r6;
        r6 = pendingReflectionUnit;
        pendingReflectionUnit = r5;
        r5 = 1;
        targetUnitTileX = (u8)Unit_GetBattleSlotProperty(r6, 0x2e);
        targetUnitTileY = (u8)Unit_GetBattleSlotProperty(r6, 0x2f);
    }
    hasValueDoublingRollOutcome = 0;
    itemArcResolutionActive = Battle_UsesItemArcTargetResolution(actionResultNode->primaryWeaponId, abilityId);
    if (p13 != 0 || actionDescriptor->commandId != 0) itemArcResolutionActive = 0;
    if (itemArcResolutionActive != 0) {
        BattleVisual_TryBuildItemArcBetweenUnits(actionResultNode->actingUnit, r6, actionResultNode->primaryWeaponId, &itemArcWorkspace);
        r6 = itemArcWorkspace.itemArcWorkspaceWords[14];
    } else {
        MI_CpuFill8(&itemArcWorkspace, 0, 0x44);
    }
    positionOverrideOriginalUnit = Battle_FindPositionOverrideOriginalUnit(positionOverrideWorkspace, r6);
    reflectionRequested = 0;
    if (actionDescriptor->reflectionDisabled == 0 && r5 == 0 && abilityRecord->reflectable != 0 && Unit_CanReflectAbilities(r6) != 0 && Unit_IgnoresAbilityReflection(actionResultNode->actingUnit) == 0) {
        reflectionRequested = 1;
        pendingReflectionUnit = actionResultNode->actingUnit;
    }
    resultAnimationId = Unit_GetAbilityResultAnimationId(r6, abilityId);
    emptyResultAnimationId = Unit_GetAbilityEmptyResultAnimationId(r6, abilityId);
    G8(0xc937) = 0;
    if (actionDescriptor->commandId == 4 && actionDescriptor->b2 == 0) {
        if (Unit_GetNthWeapon(actionResultNode->actingUnit, 1) != 0) G8(0xc937) = 1;
    }
    s38 = Unit_TestStateFlagOne(r6);
    s34 = Unit_TestFlagSafe(r6, 2);
    fadeOutRequested = 0;
    MI_CpuFill8(effectResults, 0, 0xb0);
    sameUnitSelfEffectRequested = 0;
    if (r6 == 0) {
        r7 = 0;
        goto l78690;
    }
    r7 = 0;
    if (positionOverrideOriginalUnit != 0) {
        if (Battle_GetAbilityTargetResultClass(battleContext, abilityId, actionResultNode->actingUnit, positionOverrideOriginalUnit) == 0) goto n79a58;
    }
    targetResultClass = Battle_GetAbilityTargetResultClass(battleContext, abilityId, actionResultNode->actingUnit, r6);
    if (reflectionRequested != 0) {
        if (targetResultClass == 0) {
            pendingReflectionUnit = 0;
            goto n79a58;
        }
    }
    if (reflectionRequested == 0) {
        u32 primarySourceUnit;
        s8 primaryTargetTileY;
        s8 primaryTargetTileX;
        if (actionDescriptor->b8 != 0 || positionOverrideOriginalUnit != 0 || actionDescriptor->b15) primaryEligibilityOverride = 1;
        else primaryEligibilityOverride = 0;
        primarySourceUnit = actionResultNode->actingUnit;
        MI_CpuFill8(&primaryCalculationInputs, 0, 0x1c);
        primaryCalculationInputs.sourceUnit = primarySourceUnit;
        primaryCalculationInputs.battleContext = (u32)battleContext;
        primaryCalculationInputs.targetUnit = r6;
        primaryCalculationInputs.abilityId = abilityId;
        primaryCalculationInputs.sourceTileX = sourceTileX;
        primaryCalculationInputs.sourceTileY = sourceTileY;
        primaryCalculationInputs.effectValueScaleFx12 = effectValueScaleFx12;
        primaryCalculationInputs.targetTileX = primaryTargetTileX = targetUnitTileX;
        primaryCalculationInputs.targetTileY = primaryTargetTileY = targetUnitTileY;
        primaryCalculationInputs.previewMode = previewMode;
        primaryCalculationInputs.f1 = (positionOverrideOriginalUnit == 0 && p9 == 0) ? 1 : 0;
        primaryCalculationInputs.selfEffectPass = 0;
        primaryCalculationInputs.allowEligibilityRetry = (targetResultClass == 2 || eligibilityRetryRequested != 0) ? 1 : 0;
        primaryCalculationInputs.reactionCheckAbilityId = abilityId;
        primaryCalculationInputs.eligibilityOverrideUntilOutcome = primaryEligibilityOverride;
        primaryCalculationInputs.allowFailedEligibility = actionDescriptor->b8;
        primaryCalculationInputs.f7 = actionDescriptor->b14;
        primaryCalculationInputs.f8 = (u8)p13;
        if (p9 != 0) primaryCalculationInputs.entryScriptHookDisabled = 1;
        preEffectReactionEligible = Battle_CheckReactionAbilityFromUnitFlags(actionResultNode->actingUnit, r6, sourceTileX, sourceTileY, primaryTargetTileX, primaryTargetTileY, abilityId, &resolutionWorkspace.preEffectReactionAbilityId);
        r7 = Battle_CalculateAbilityEffectResults(effectResults, &primaryCalculationInputs);
        hasValueDoublingRollOutcome |= BattleResult_HasValueDoublingRollOutcome(effectResults, r7);
        if (r7 == 0) {
            if (positionOverrideOriginalUnit != 0) {
                r7 = 1;
                MI_CpuFill8(effectResults, 0, 0xb0);
            } else {
                if ((eligibilityRetryRequested != 0 || r5 != 0) == 0) goto n79a58;
                primaryCalculationInputs.allowEligibilityRetry = 1;
                r7 = Battle_CalculateAbilityEffectResults(effectResults, &primaryCalculationInputs);
                hasValueDoublingRollOutcome |= BattleResult_HasValueDoublingRollOutcome(effectResults, r7);
            }
        }
    }
l78690:
    if (BattleResult_HasUnitSelfEffectFollowupRequest(effectResults, r7) != 0) sameUnitSelfEffectRequested = 1;
    if (BattleResult_HasEquipmentRecoveryUse(effectResults, r7) != 0) equipmentRecoveryUseRecorded = 1;
    if (BattleResult_HasFadeOutRequest(effectResults, r7) != 0) fadeOutRequested = 1;
    dropQueryOverrideRequested |= BattleResult_HasDropQueryOverride(effectResults, r7);
    tileDisplacementRequested = actionDescriptor->tileDisplacementRequested;
    if (p9 != 0 && reactionAbilityId == 0x349) goto l78730;
    if (BattleResult_HasTileDisplacementRequest(effectResults, r7) == 0) goto l78744;
l78730:
    tileDisplacementRequested = 1;
    resolutionStatusFlags |= 1;
l78744:
    if (r6 != 0) Unit_RecordAbilityFiveOutcome(r6, abilityId);
    unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 0, 0);
    unitResultNode->reflectionRequested = reflectionRequested;
    *(ItemArcWorkspaceWordsView *)((u8 *)unitResultNode + 0x1c) = itemArcWorkspace;
    unitResultNode->unit = r6;
    unitResultNode->positionOverrideOriginalUnit = positionOverrideOriginalUnit;
    unitResultNode->itemArcActive = itemArcResolutionActive;
    unitResultNode->presentationCount = 0;
    unitResultNode->targetTileX = currentTargetTile[0];
    unitResultNode->targetTileY = currentTargetTile[1];
    if (r6 != 0) unitResultNode->facingDirection = (u8)Unit_GetBattleSlotProperty(r6, 0x30);
    if (reflectionRequested != 0) {
        if (r6 != 0 && actionResultNode->actingUnit != 0 && Unit_HaveDifferentUnitFlagsBit0(actionResultNode->actingUnit, r6) != 0) {
            Unit_RecordAbilityReflection(r6);
            Unit_RecordAiOutcomeAdjustmentRequest(actionResultNode->actingUnit);
        }
        unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
        goto l7926c;
    }
    if (r6 != 0 && Unit_CanReflectAbilities(r6) == 0) Unit_ClearRecordedAbilityReflection(r6);
    unitResultNode->u.presentations[0].weaponId = Unit_GetNthWeapon(actionResultNode->actingUnit, G8(0xc937));
    BattleResult_BuildUnitPresentation(battleContext, unitResultNode->u.presentations, effectResults, r7, resultAnimationId, emptyResultAnimationId, 0, 0, p13 ? 0 : actionResultNode->actingUnit, r6, unitResultNode->u.presentations[0].weaponId, abilityId, actionDescriptor->commandId, resultWorkContext, 1);
    Battle_AppendResultNotifications(resultListOwner, effectResults, r7, actionResultNode->actingUnit, r6);
    nextPresentationView = (BattleUnitResultView *)((u8 *)unitResultNode + 0x98);
    unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
    if (BattleResult_HasSecondaryPresentationPhase(effectResults, r7) != 0) {
        BattleResult_BuildUnitPresentation(battleContext, nextPresentationView, effectResults, r7, resultAnimationId, emptyResultAnimationId, 0, 1, p13 ? 0 : actionResultNode->actingUnit, r6, ((u16 *)nextPresentationView)[3], abilityId, actionDescriptor->commandId, resultWorkContext, 1);
        nextPresentationView = (BattleUnitResultView *)((u8 *)nextPresentationView + 0x38);
        unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
    }
    resolutionWorkspace.primaryOutcomeFlags = BattleResult_GetOutcomeFlags(effectResults, r7);
    if (previewMode == 0) {
        if (BattleResult_HasRandomRelocationRequest(effectResults, r7) != 0 || BattleResult_HasBeyondUnitRelocationRequest(effectResults, r7) != 0) {
            if (BattleResult_HasBeyondUnitRelocationRequest(effectResults, r7) != 0) {
                if (Battle_FindTraversableTileBeyondUnit(actionResultNode->actingUnit, r6, &resolutionWorkspace.relocationDestinationTileX, &resolutionWorkspace.relocationDestinationTileY) == 0) {
                    resolutionWorkspace.relocationDestinationTileX = Unit_GetBattleSlotProperty(r6, 0x2e);
                    resolutionWorkspace.relocationDestinationTileY = Unit_GetBattleSlotProperty(r6, 0x2f);
                }
            } else {
                u32 randomRelocationOriginTileX = Unit_GetBattleSlotProperty(r6, 0x2e);
                u32 randomRelocationOriginTileY = Unit_GetBattleSlotProperty(r6, 0x2f);
                Battle_ChooseRandomTraversableDestination(r6, (u8)randomRelocationOriginTileX, (u8)randomRelocationOriginTileY, &resolutionWorkspace.relocationDestinationTileX, &resolutionWorkspace.relocationDestinationTileY);
            }
            unitResultNode->relocationDestinationPresent = 1;
            unitResultNode->u.tail.resultTileX = resolutionWorkspace.relocationDestinationTileX;
            unitResultNode->u.tail.resultTileY = resolutionWorkspace.relocationDestinationTileY;
            {
                u8 *relocationUnitSlot = (u8 *)Unit_GetProperty(r6, 1);
                relocationUnitSlot[8] = resolutionWorkspace.relocationDestinationTileX;
                relocationUnitSlot[9] = resolutionWorkspace.relocationDestinationTileY;
            }
            Battle_QueueUnitTileInteractions(battleContext, resultWorkContext, r6);
        }
    }
    if (previewMode == 0 && BattleResult_HasNearbyRelocationRequest(effectResults, r7) != 0) {
        u32 nearbyRelocationOriginTileX = Unit_GetBattleSlotProperty(r6, 0x2e);
        u32 nearbyRelocationOriginTileY = Unit_GetBattleSlotProperty(r6, 0x2f);
        Battle_FindNearbyTraversableUnitDestination(actionResultNode->actingUnit, r6, (u8)nearbyRelocationOriginTileX, (u8)nearbyRelocationOriginTileY, &resolutionWorkspace.nearbyDestinationTileX, &resolutionWorkspace.nearbyDestinationTileY);
        unitResultNode->relocationDestinationPresent = 1;
        unitResultNode->u.tail.resultTileX = resolutionWorkspace.nearbyDestinationTileX;
        unitResultNode->u.tail.resultTileY = resolutionWorkspace.nearbyDestinationTileY;
        {
            u8 *nearbyRelocationUnitSlot = (u8 *)Unit_GetProperty(r6, 1);
            nearbyRelocationUnitSlot[8] = resolutionWorkspace.nearbyDestinationTileX;
            nearbyRelocationUnitSlot[9] = resolutionWorkspace.nearbyDestinationTileY;
        }
        Battle_QueueUnitTileInteractions(battleContext, resultWorkContext, r6);
    }
    if (selfEffectsProcessed == 0) {
        selfEffectsProcessed = 1;
        selfEffectResultNode = Battle_ResolveSelfAbilityEffects(effectResults + r7, resultListOwner, battleContext, actionDescriptor, actionResultNode, sourceTileX, sourceTileY, targetUnitTileX, targetUnitTileY, previewMode, 0, resultWorkContext);
    }
    if (abilityRecord->additionalWeaponPassEnabled != 0 && Unit_GetNthWeapon(actionResultNode->actingUnit, 1) != 0) {
        s8 secondaryTargetTileY;
        s8 secondaryTargetTileX;
        if (r6 == 0) {
            resultAnimationId = 0xff;
            emptyResultAnimationId = 0xff;
        } else {
            resultAnimationId = Unit_GetAbilityResultAnimationId(r6, abilityId);
            emptyResultAnimationId = Unit_GetAbilityEmptyResultAnimationId(r6, abilityId);
        }
        G8(0xc937) = 1;
        if (actionDescriptor->commandId == 4 && actionDescriptor->b2 != 0) G8(0xc937) = 0;
        ((u16 *)nextPresentationView)[3] = Unit_GetNthWeapon(actionResultNode->actingUnit, G8(0xc937));
        if (r6 == 0) {
            r7 = 0;
            goto l78fc0;
        }
        if (positionOverrideOriginalUnit == 0) {
            targetUnitTileX = (u8)Unit_GetBattleSlotProperty(r6, 0x2e);
            targetUnitTileY = (u8)Unit_GetBattleSlotProperty(r6, 0x2f);
        }
        if (actionDescriptor->b8 != 0 || positionOverrideOriginalUnit != 0) secondaryEligibilityOverride = 1; else secondaryEligibilityOverride = 0;
        if (eligibilityRetryRequested != 0 || Unit_TestStateFlagOne(r6) != 0 || Unit_TestFlagSafe(r6, 2) != 0) r7 = 1; else r7 = 0;
        secondaryWeaponSourceUnit = actionResultNode->actingUnit;
        MI_CpuFill8(&secondaryWeaponCalculationInputs, 0, 0x1c);
        secondaryWeaponCalculationInputs.battleContext = (u32)battleContext;
        secondaryWeaponCalculationInputs.sourceUnit = secondaryWeaponSourceUnit;
        secondaryWeaponCalculationInputs.targetUnit = r6;
        secondaryWeaponCalculationInputs.abilityId = abilityId;
        secondaryWeaponCalculationInputs.sourceTileX = sourceTileX;
        secondaryWeaponCalculationInputs.sourceTileY = sourceTileY;
        secondaryWeaponCalculationInputs.effectValueScaleFx12 = effectValueScaleFx12;
        secondaryWeaponCalculationInputs.targetTileX = secondaryTargetTileX = targetUnitTileX;
        secondaryWeaponCalculationInputs.targetTileY = secondaryTargetTileY = targetUnitTileY;
        secondaryWeaponCalculationInputs.previewMode = previewMode;
        secondaryWeaponCalculationInputs.f1 = (positionOverrideOriginalUnit == 0 && p9 == 0) ? 1 : 0;
        secondaryWeaponCalculationInputs.reactionCheckAbilityId = abilityId;
        secondaryWeaponCalculationInputs.selfEffectPass = 0;
        secondaryWeaponCalculationInputs.allowEligibilityRetry = r7;
        secondaryWeaponCalculationInputs.eligibilityOverrideUntilOutcome = secondaryEligibilityOverride;
        secondaryWeaponCalculationInputs.allowFailedEligibility = actionDescriptor->b8;
        secondaryWeaponCalculationInputs.f7 = actionDescriptor->b14;
        secondaryWeaponCalculationInputs.f8 = (u8)p13;
        if (p9 != 0) secondaryWeaponCalculationInputs.entryScriptHookDisabled = 1;
        preEffectReactionEligible = Battle_CheckReactionAbilityFromUnitFlags(actionResultNode->actingUnit, r6, sourceTileX, sourceTileY, secondaryTargetTileX, secondaryTargetTileY, abilityId, &resolutionWorkspace.preEffectReactionAbilityId);
        r7 = Battle_CalculateAbilityEffectResults(effectResults, &secondaryWeaponCalculationInputs);
        hasValueDoublingRollOutcome |= BattleResult_HasValueDoublingRollOutcome(effectResults, r7);
        if (BattleResult_HasUnitSelfEffectFollowupRequest(effectResults, r7) != 0) sameUnitSelfEffectRequested = 1;
        if (BattleResult_HasEquipmentRecoveryUse(effectResults, r7) != 0) equipmentRecoveryUseRecorded = 1;
        if (BattleResult_HasFadeOutRequest(effectResults, r7) != 0) fadeOutRequested = 1;
        if (BattleResult_HasTileDisplacementRequest(effectResults, r7) != 0) {
            tileDisplacementRequested = 1;
            resolutionStatusFlags |= 1;
        }
    l78fc0:
        G8(0xc937) = 0;
        BattleResult_BuildUnitPresentation(battleContext, nextPresentationView, effectResults, r7, resultAnimationId, emptyResultAnimationId, 0, 0, p13 ? 0 : actionResultNode->actingUnit, r6, ((u16 *)nextPresentationView)[3], abilityId, actionDescriptor->commandId, resultWorkContext, 1);
        Battle_AppendResultNotifications(resultListOwner, effectResults, r7, actionResultNode->actingUnit, r6);
        resolutionWorkspace.secondaryWeaponOutcomeFlags = BattleResult_GetOutcomeFlags(effectResults, r7);
        unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
        if (p13 != 0) actionResultNode->actionPresentationMode = 8; else actionResultNode->actionPresentationMode = 1;
    }
    if (actionDescriptor->b2 == 0 && positionOverrideOriginalUnit == 0 && (previewMode == 0 || actionDescriptor->tileDisplacementRequested) && tileDisplacementRequested != 0 && BattleResult_HasNonemptyUnitPresentations(unitResultNode) != 0) {
        sameUnitSelfEffectRequested |= Battle_TryDisplaceUnitAndApplyHeightChangeEffects(battleContext, sourceTileX, sourceTileY, (u16)actionDescriptor->abilityId, actionResultNode->actingUnit, r6, unitResultNode, resultWorkContext, previewMode, actionResultNode->facingDirection, p13, p9, positionOverrideWorkspace);
    }
    if (positionOverrideOriginalUnit == 0) {
        targetUnitTileX = (u8)Unit_GetBattleSlotProperty(r6, 0x2e);
        targetUnitTileY = (u8)Unit_GetBattleSlotProperty(r6, 0x2f);
    }
    if (s38 == 0 && Unit_TestStateFlagOne(r6) != 0) s38 = 1; else s38 = 0;
    if (s34 == 0 && Unit_TestFlagSafe(r6, 2) != 0) s34 = 1; else s34 = 0;
    if (s38 != 0 || s34 != 0 || fadeOutRequested != 0) {
        Battle_AppendUnitStateChangeRecord(r6, s34, fadeOutRequested, sameUnitSelfEffectRequested, equipmentRecoveryUseRecorded, 0, dropQueryOverrideRequested, resultWorkContext);
    }
    if (r6 == 0 || s34 != 0 || s38 != 0) {
        unitResultNode->stateAnimationId = 0xff;
    } else {
        unitResultNode->stateAnimationId = Unit_GetStateAnimationId(r6);
    }
l7926c:
    if (positionOverrideOriginalUnit == 0 && p9 == 0 && r6 != 0) {
        r7 = Battle_CheckReactionAbilityFromUnitFlags(actionResultNode->actingUnit, r6, sourceTileX, sourceTileY, (s8)targetUnitTileX, (s8)targetUnitTileY, abilityId, &resolutionWorkspace.reactionAbilityId);
        if (Ability_UsesCurrentUnitFlagsForReactionCheck(resolutionWorkspace.reactionAbilityId) != 0) {
            if (!(preEffectReactionEligible != 0 && r7 != 0)) r7 = 0;
        }
        if (p13 != 0) {
            if (Ability_IsAllowedForFallbackReaction(resolutionWorkspace.reactionAbilityId) == 0) r7 = 0;
        }
        {
            s32 reactionEligible = r7;
            r7 = BattleResult_SumPresentationValueChanges(unitResultNode, &resolutionWorkspace.secondValueChannelTotal);
            if (reactionEligible == 0) goto n79a58;
        }
        outcomeHookRequested = 0;
        switch (resolutionWorkspace.reactionAbilityId) {
        case 0x336:
        case 0x337:
        case 0x338:
        case 0x348:
        case 0x34b:
            if (Unit_TestFlag(r6, 3) == 0) goto n79a14;
        case 0x341:
        case 0x343:
        case 0x344:
        case 0x346:
        case 0x34a:
        case 0x34c:
            if (hasValueDoublingRollOutcome == 0 && resolutionWorkspace.reactionAbilityId == 0x34a) goto n79a14;
            if (r7 <= 0) goto n79a14;
            if (resolutionWorkspace.reactionAbilityId == 0x344) r7 = (s16)resourceCostMagnitude;
            Battle_QueueUnitFollowupAction(resultWorkContext, actionResultNode->actingUnit, r6, resolutionWorkspace.reactionAbilityId, (u16)actionResultNode->actionDescriptor.abilityId, (u16)actionResultNode->actionDescriptor.abilityArgument, r7);
            goto n79a14;
        case 0x339:
            BattleResult_SetAllPresentationAnimationIds(unitResultNode, 0x1f);
            unitResultNode->facingDirection = Dir_FromDelta((s8)(sourceTileX - targetUnitTileX), (s8)(sourceTileY - targetUnitTileY));
            unitResultNode->u.presentations[0].valueCountAndFlags |= 0x100;
            {
                s32 presentationClearIndex;
                presentationClearIndex = 0;
                goto c79488;
            b79488:
                unitResultNode->u.presentations[presentationClearIndex].presentationFlags = 0;
                presentationClearIndex++;
            c79488:
                if (presentationClearIndex < unitResultNode->presentationCount) goto b79488;
            }
            if (flg(actionResultNode->actingUnit, 1)) {
                if (!flg(r6, 1)) {
                    O8 *itemReturnNotification = (O8 *)Mem_AllocHeap5Tail(0x20);
                    MI_CpuFill8(itemReturnNotification, 0, 0x20);
                    *(u16 *)((u8 *)itemReturnNotification + 0x10) = actionDescriptor->selectionArgument.half;
                    *(u8 *)((u8 *)itemReturnNotification + 0x1c) = 0;
                    *(u32 *)(resultListOwner + 0x18) = List_Append(*(u32 *)(resultListOwner + 0x18), itemReturnNotification);
                }
            }
            if (!flg(r6, 1)) Inventory_AdjustQuantity(actionDescriptor->selectionArgument.half, 1);
            outcomeHookRequested = 1;
            goto n79a14;
        case 0x347:
            if (r7 <= 0) goto n79a14;
        case 0x33a:
        case 0x33b:
        case 0x345:
            if (resolutionWorkspace.reactionAbilityId == 0x345) {
                if (!(r7 > 0 && resolutionWorkspace.secondValueChannelTotal > 0)) goto n79a14;
                unitResultNode->u.presentations[0].presentationFlags |= 0x200;
            }
            BattleResult_SetAllPresentationAnimationIds(unitResultNode, 0x17);
            outcomeHookRequested = 1;
            goto n79a14;
        case 0x33c:
            BattleResult_SetAllPresentationAnimationIds(unitResultNode, 0x16);
            unitResultNode->u.presentations[0].presentationFlags |= 0x200;
        case 0x33d:
        case 0x33f:
        case 0x340:
            if (resolutionWorkspace.reactionAbilityId == 0x33f) {
                if (BattleResult_HasNonemptyUnitPresentations(unitResultNode) == 0) goto n79a14;
            }
        case 0x349:
            Battle_QueueUnitFollowupAction(resultWorkContext, actionResultNode->actingUnit, r6, resolutionWorkspace.reactionAbilityId, (u16)actionResultNode->actionDescriptor.abilityId, (u16)actionResultNode->actionDescriptor.abilityArgument, r7);
            goto n79a14;
        case 0x33e:
            actionResultNode->actionResultFlags |= 2;
            BattleResult_SetAllPresentationAnimationIds(unitResultNode, 0x20);
            r7 = actionResultNode->actingUnit;
            selfReactionAbilityId = actionResultNode->actionDescriptor.abilityId;
            MI_CpuFill8(&selfReactionCalculationInputs, 0, 0x1c);
            selfReactionCalculationInputs.battleContext = (u32)battleContext;
            selfReactionCalculationInputs.sourceUnit = r7;
            selfReactionCalculationInputs.targetUnit = r7;
            selfReactionCalculationInputs.abilityId = selfReactionAbilityId;
            selfReactionCalculationInputs.reactionCheckAbilityId = selfReactionAbilityId;
            selfReactionCalculationInputs.sourceTileX = sourceTileX;
            selfReactionCalculationInputs.sourceTileY = sourceTileY;
            selfReactionCalculationInputs.targetTileX = (s8)sourceTileX;
            selfReactionCalculationInputs.targetTileY = (s8)sourceTileY;
            selfReactionCalculationInputs.effectValueScaleFx12 = effectValueScaleFx12;
            selfReactionCalculationInputs.previewMode = previewMode;
            selfReactionCalculationInputs.f1 = 0;
            selfReactionCalculationInputs.selfEffectPass = 0;
            selfReactionCalculationInputs.allowEligibilityRetry = 0;
            selfReactionCalculationInputs.eligibilityOverrideUntilOutcome = 0;
            r7 = Battle_CalculateAbilityEffectResults(effectResults, &selfReactionCalculationInputs);
            unitResultNode->facingDirection = Dir_FromDelta((s8)(sourceTileX - targetUnitTileX), (s8)(sourceTileY - targetUnitTileY));
            unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 0, 1);
            unitResultNode->facingDirection = actionResultNode->facingDirection;
            *(ItemArcWorkspaceWordsView *)((u8 *)unitResultNode + 0x1c) = itemArcWorkspace;
            unitResultNode->unit = actionResultNode->actingUnit;
            unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
            unitResultNode->itemArcActive = itemArcResolutionActive;
            *(ItemArcControlPointStorageView *)((u8 *)unitResultNode + 0x1c) = *(ItemArcControlPointStorageView *)((u8 *)&itemArcWorkspace + 0x20);
            *(ItemArcControlPointStorageView *)((u8 *)unitResultNode + 0x3c) = *(ItemArcControlPointStorageView *)&itemArcWorkspace;
            resultAnimationId = Unit_GetAbilityResultAnimationId(actionResultNode->actingUnit, (u16)actionResultNode->actionDescriptor.abilityId);
            emptyResultAnimationId = Unit_GetAbilityEmptyResultAnimationId(actionResultNode->actingUnit, (u16)actionResultNode->actionDescriptor.abilityId);
            unitResultNode->u.presentations[0].weaponId = Unit_GetNthWeapon(actionResultNode->actingUnit, 0);
            BattleResult_BuildUnitPresentation(battleContext, unitResultNode->u.presentations, effectResults, r7, resultAnimationId, emptyResultAnimationId, 0, 0, 0, actionResultNode->actingUnit, 0, 0, 0, resultWorkContext, 1);
            sameUnitSelfEffectRequested = 0;
            if (BattleResult_HasUnitSelfEffectFollowupRequest(effectResults, r7) != 0) sameUnitSelfEffectRequested = 1;
            if (BattleResult_HasEquipmentRecoveryUse(effectResults, r7) != 0) equipmentRecoveryUseRecorded = 1;
            if (BattleResult_HasTileDisplacementRequest(effectResults, r7) != 0) {
                Dir_GetDelta(actionResultNode->facingDirection, &resolutionWorkspace.reverseDirectionX, &resolutionWorkspace.reverseDirectionY);
                resolutionWorkspace.reverseDirectionX *= -1;
                resolutionWorkspace.reverseDirectionY *= -1;
                sameUnitSelfEffectRequested |= Battle_TryDisplaceUnitAndApplyHeightChangeEffects(battleContext, targetUnitTileX, targetUnitTileY, 0x31f, r6, actionResultNode->actingUnit, unitResultNode, resultWorkContext, previewMode, Dir_FromDelta(resolutionWorkspace.reverseDirectionX, resolutionWorkspace.reverseDirectionY), 0, 1, positionOverrideWorkspace);
            }
            if (Unit_TestStateFlagOne(actionResultNode->actingUnit) != 0 || Unit_TestFlagSafe(actionResultNode->actingUnit, 2) != 0) {
                Battle_AppendUnitStateChangeRecord(actionResultNode->actingUnit, Unit_TestFlagSafe(actionResultNode->actingUnit, 2), 0, sameUnitSelfEffectRequested, equipmentRecoveryUseRecorded, 0, 0, resultWorkContext);
            }
            outcomeHookRequested = 1;
            goto n79a14;
        case 0x342:
            Battle_QueueUnitFollowupAction(resultWorkContext, actionResultNode->actingUnit, r6, resolutionWorkspace.reactionAbilityId, (u16)actionResultNode->actionDescriptor.abilityId, (u16)actionResultNode->actionDescriptor.abilityArgument, r7);
            goto n79a14;
        default:
            break;
        }
    n79a14:
        if (outcomeHookRequested != 0 && previewMode == 0) {
            if (BattleScript_CallUnitOutcomeHook(battleContext + 0x94 + 0xc400, r6) != 0) {
                G32(0xc930) |= 8;
            }
        }
    }
n79a58:
    r6 = resultUnitSlot;
    resultUnitSlot = Battle_FindNextResultUnitSlot(previousActionResultNode, r6, positionOverrideWorkspace);
c79a70:
    if (resultUnitSlot >= 0) goto b780e8;
    if (pendingReflectionUnit != 0) goto b780e8;
    targetTileIndex = targetTileIndex + 1;
    currentTargetTile = currentTargetTile + 2;
c79aa0:
    if (targetTileIndex < targetTileCount) goto b77ff8;
    if (Ability_UsesTargetModeEighteen(abilityId) != 0) {
        s32 positionFlagResultCount;
        Dir_ShufflePositions(targetTiles, targetTileCount);
        positionFlagResultCount = targetTileCount;
        if (targetTileCount > 3) positionFlagResultCount = 3;
        currentTargetTile = targetTiles;
        k3 = 0;
        goto c79b6c;
    b79af4:
        unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 0, 0);
        unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
        unitResultNode->u.tail.resultTileX = currentTargetTile[0];
        unitResultNode->u.tail.resultTileY = currentTargetTile[1];
        SaveData_SetFlag((u16)Dir_GetConfiguredPositionGroupFlagId(Dir_FindConfiguredPositionGroup(currentTargetTile)), 1);
        k3++;
        currentTargetTile = currentTargetTile + 2;
    c79b6c:
        if (k3 < positionFlagResultCount) goto b79af4;
    }
    if (selfEffectsProcessed == 0) {
        selfEffectResultNode = Battle_ResolveSelfAbilityEffects(effectResultBuffer, resultListOwner, battleContext, actionDescriptor, actionResultNode, sourceTileX, sourceTileY, sourceTileX, sourceTileY, previewMode, 0, resultWorkContext);
    }
    if (Ability_HasEffectOperation0F(abilityId) != 0) {
        currentTargetTile = targetTiles;
        targetTileIndex = 0;
        goto c79d34;
    b79c00:
        if (Unit_FindAtTile(currentTargetTile[0], currentTargetTile[1]) == 0) {
            s32 hv;
            u8 createdUnitDirection;
            if (Battle_HasUnitPlacementCapacity(-1) == 0) goto l79d44;
            createdUnitDirection = Battle_GetDirectionToFilteredUnitCentroid(flg(initiatingUnit, 1) == 0, currentTargetTile[0], currentTargetTile[1]);
            hv = EventScript_ResolvePlacementTemplateIndex(0x7f);
            if (hv != 0xff) {
                hv = Unit_FindOrCreateFromEventTemplate((u8)hv, 0x80, currentTargetTile[0], currentTargetTile[1], createdUnitDirection);
                Battle_SetUnitReadinessToOneHundred(hv);
                MenuGraphics_AppendUnitResourceLoad(hv);
                UnitActor_SetVisibleByUnit(hv, 1);
                UnitActor_SetAlphaByUnit(hv, 0);
                unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 0, 0);
                unitResultNode->unit = hv;
                unitResultNode->facingDirection = createdUnitDirection;
                unitResultNode->u.presentations[0].presentationFlags |= 0x8000;
                unitResultNode->u.presentations[0].presentationAnimationId = 0x1e;
                unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
            }
        }
        targetTileIndex = targetTileIndex + 1;
        currentTargetTile = currentTargetTile + 2;
    c79d34:
        if (targetTileIndex < targetTileCount) goto b79c00;
    }
l79d44:
    if (previewMode == 0) {
        if ((Ability_HasEffectType2A(abilityId) != 0 && !flg(actionResultNode->actingUnit, 1)) || actionDescriptor->placementUnitOverride != 0) {
            if (actionDescriptor->placementUnitOverride != 0) {
                placementUnits[0] = actionDescriptor->placementUnitOverride;
                placementUnitCount = 1;
            } else {
                placementUnitCount = UnitList_CollectUnitsWithUnsetTilePosition(placementUnits, 0xc);
                if (Ability_UsesUnitCenteredPlacementTiles(abilityId) != 0) {
                    Mem_Free(targetTiles);
                    Map_GetTileDimensions(&resolutionWorkspace.mapWidthTiles, &resolutionWorkspace.mapHeightTiles);
                    targetTiles = Mem_AllocHeap5(Battle_CollectUnitCenteredDiamondTiles(actionResultNode->actingUnit, 0) << 1);
                    targetTileCount = Battle_CollectUnitCenteredDiamondTiles(actionResultNode->actingUnit, targetTiles);
                }
                placementUnitCount = Battle_SelectUnitsForFreeTiles(placementUnits, placementUnitCount, targetTiles, targetTileCount);
            }
            currentTargetTile = targetTiles;
            k3 = 0;
            goto c7a168;
        b79e30:
            targetTileIndex = 0;
            goto c7a154;
        b79e4c:
            if (Unit_FindAtTile(currentTargetTile[0], currentTargetTile[1]) != 0) goto n7a13c;
            if (Unit_IsTileTraversable(placementUnits[k3], (s8)currentTargetTile[0], (s8)currentTargetTile[1]) == 0) goto n7a13c;
            placementUnitSlot = (u8 *)Unit_GetProperty(placementUnits[k3], 1);
            if (abilityRecord->allowsSelfTarget == 0 && p9 == 0 && actionResultNode->actingUnit == placementUnits[k3]) goto n7a164;
            {
                u32 placementSourceUnit;
                unsigned long placementTargetUnit;
                u8 placementTileY = ((volatile u8 *)currentTargetTile)[1];
                u8 placementTileX = ((volatile u8 *)currentTargetTile)[0];
                placementTargetUnit = placementUnits[k3];
                placementSourceUnit = actionResultNode->actingUnit;
                MI_CpuFill8(&placementCalculationInputs, 0, 0x1c);
                placementCalculationInputs.sourceUnit = placementSourceUnit;
                placementCalculationInputs.targetTileX = placementTileX;
                placementCalculationInputs.targetUnit = placementTargetUnit;
                placementCalculationInputs.targetTileY = placementTileY;
                placementCalculationInputs.battleContext = (u32)battleContext;
                placementCalculationInputs.abilityId = abilityId;
                placementCalculationInputs.sourceTileX = sourceTileX;
                placementCalculationInputs.sourceTileY = sourceTileY;
                placementCalculationInputs.effectValueScaleFx12 = effectValueScaleFx12;
                placementCalculationInputs.previewMode = previewMode;
                placementCalculationInputs.f1 = resultWorkContext != 0;
                placementCalculationInputs.selfEffectPass = 0;
                placementCalculationInputs.allowEligibilityRetry = 0;
                placementCalculationInputs.eligibilityOverrideUntilOutcome = 0;
                placementCalculationInputs.reactionCheckAbilityId = abilityId;
                calculationResultCount = Battle_CalculateAbilityEffectResults(placementEffectResults, &placementCalculationInputs);
                if (calculationResultCount == 0) goto n7a13c;
                if (BattleResult_HasUnitPlacementRequest(placementEffectResults, calculationResultCount) == 0) goto n7a13c;
                unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 0, 0);
                unitResultNode->unit = placementUnits[k3];
                unitResultNode->u.presentations[0].weaponId = Unit_GetNthWeapon(actionResultNode->actingUnit, 0);
                placementUnitSlot[8] = currentTargetTile[0];
                placementUnitSlot[9] = currentTargetTile[1];
                Unit_SetBattleDirectionIfAllowed(placementUnits[k3], Rand_NextU32(0) & 3);
                unitResultNode->facingDirection = placementUnitSlot[0xa];
                unitResultNode->stateAnimationId = 0xfffe;
                resultAnimationId = Unit_GetAbilityResultAnimationId(placementUnits[k3], (u16)actionResultNode->actionDescriptor.abilityId);
                if (actionDescriptor->placementUnitOverride == 0) resultAnimationId = 0x1e;
                placementTargetUnit = placementUnits[k3];
                emptyResultAnimationId = Unit_GetAbilityEmptyResultAnimationId(placementTargetUnit, abilityId);
                BattleResult_BuildUnitPresentation(battleContext, unitResultNode->u.presentations, placementEffectResults, calculationResultCount, resultAnimationId, emptyResultAnimationId, 0, 0, 0, placementTargetUnit, 0, 0, 0, resultWorkContext, 1);
                unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
                UnitActor_SetAlpha(UnitActor_GetOrCreateDefault(battleContext + 0x9db8, placementUnits[k3]), 0);
                goto d7a11c;
            d7a10c:
                (*(void (**)(u32))(*(u32 *)(battleContext + 0xc90c) + 0xc))(1);
            d7a11c:
                if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x9db8, placementUnits[k3]) == 0) goto d7a10c;
                goto n7a164;
            }
        n7a13c:
            targetTileIndex = targetTileIndex + 1;
            currentTargetTile = currentTargetTile + 2;
        c7a154:
            if (targetTileIndex < targetTileCount) goto b79e4c;
        n7a164:
            k3++;
        c7a168:
            if (k3 < placementUnitCount) goto b79e30;
        }
    }
    if (Ability_UsesContiguousTargetDisplacement((u16)actionDescriptor->abilityId) != 0) actionResultNode->actionPresentationMode = 0xd;
    actionResultNode->actorStateAnimationId = Unit_GetStateAnimationId(actionResultNode->actingUnit);
    if (selfEffectResultNode != 0) {
        O8 *selfEffectListOwner = (O8 *)resultWorkContext;
        selfEffectListOwner->stateChangeRecordHead = List_Append(selfEffectListOwner->stateChangeRecordHead, selfEffectResultNode);
    }
    if (Battle_CountActionUnitEntries(actionResultNode) == 0) {
        resolutionStatusFlags |= 2;
        *(u16 *)((u8 *)actionResultNode->actingUnit + 0x38) = resourceValueBeforeCost;
    }
    Battle_RestoreTemporaryUnitPositions(positionOverrideWorkspace);
    Battle_MoveDisplacementMarksToFinalUnitResults(actionResultNode);
    Mem_Free(targetTiles);
    Battle_ProcessQueuedUnitTileInteractions(resultListOwner, battleContext, resultWorkContext, previewMode);
    return resolutionStatusFlags;
}
