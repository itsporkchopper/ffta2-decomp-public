#include "types.h"
typedef struct {
    u8 x, y;
    u16 b0 : 1; u16 b1 : 1; u16 b2 : 1; u16 kind : 5;
    u16 b8 : 1; u16 b9 : 1; u16 b10 : 1; u16 b11 : 1; u16 b12 : 1; u16 b13 : 1; u16 b14 : 1; u16 b15 : 1;
    u32 f4; u32 f8; u32 fc; u32 f10;
    u8 f14; u8 pad15[3]; union { u32 word; u16 half; } t18;
} A;
typedef struct {
    u8 pad0[0x10]; A actionDescriptor;
    u16 f2c; u16 primaryWeaponId; u16 f30; u16 actorStateAnimationId; u8 facingDirection; u8 f35; u16 f36; u32 actingUnit;
} BattleActionResultPrefix;
typedef struct {
    u8 pad0[0x10]; u32 unit; u32 positionOverrideOriginalUnit; u16 stateAnimationId;
    u8 presentationCount : 4; u8 n_hi : 4; u8 facingDirection : 4; u8 itemArcActive : 1; u8 b5 : 1; u8 reflectionRequested : 1; u8 b7 : 1;
    u32 body[17];
    union {
        struct { u32 f0; u16 f4; u16 f6; u16 f8; u16 fa; u8 pad[0x2c]; } el[5];
        struct { u8 pad[0x114]; u8 f174; u8 f175; u8 pad176[2]; } tail;
    } u;
    u8 targetTileX; u8 targetTileY;
} BattleUnitResultView;
typedef struct {
    u32 battleContext; u32 sourceUnit; u32 targetUnit; u16 abilityId; u16 h1; u8 sourceTileX, sourceTileY; s8 targetTileX, targetTileY; s32 effectValueScaleFx12;
    u32 f0 : 1; u32 f1 : 1; u32 f2 : 1; u32 f3 : 1; u32 f4 : 1; u32 f5 : 1; u32 f6 : 1; u32 f7 : 1; u32 f8 : 1;
} BattleAbilityEffectCalculationInput;
typedef struct { u32 f0; u32 f4; u32 f8; u8 pad[0x20]; } Rs;
typedef struct { u8 pad[0x20]; u32 pad0 : 1; u32 b1 : 1; u32 pad2 : 5; u32 b7 : 1; u32 pad8 : 3; u32 b11 : 1; u32 pad12 : 9; u32 b21 : 1; } Rec;
typedef struct { u32 pad; u32 f4; u32 f8; u32 fc; u32 f10; } Item;
typedef struct { u32 w[17]; } B44;
typedef struct { u32 w[4]; } B16;
typedef struct { u8 pad[0xc]; u32 f0c; } O8;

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
extern Item *Battle_GetActionUnitEntryByIndex(u32, s32);
extern s32 Ability_HasBeyondUnitRelocationOperation(u16);
extern void Dir_ShufflePositions(u8 *, s32);
extern s32 Battle_FindEligibleAbilityTargetTile(u32, u8 *, u8 *, s32, u8 *, u16);
extern s32 Ability_UsesRandomUnitTargetSelection(u16);
extern u32 Unit_FindAtTile(u32, u32);
extern s32 Battle_GetAbilityTargetResultClass(u8 *, u32, u32, u32);
extern s32 Battle_ApplyAbilityResourceCost(u8 *, A *, BattleActionResultPrefix *, s32, s32);
extern s32 Battle_CalculateAbilityEffectResults(Rs *, BattleAbilityEffectCalculationInput *);
extern void Battle_AppendResultNotifications(u32, Rs *, s32, u32, u32);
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
extern s32 func_020621f8(u32);
extern s32 Unit_TestFlagSafe(u32, s32);
extern s32 Battle_CheckReactionAbilityFromUnitFlags(u32, u32, u32, u32, s8, s8, u16, u16 *);
extern s32 func_020763e4(Rs *, s32);
extern s32 func_02076354(Rs *, s32);
extern s32 func_0207631c(Rs *, s32);
extern s32 BattleResult_HasFadeOutRequest(Rs *, s32);
extern s32 BattleResult_HasDropQueryOverride(Rs *, s32);
extern s32 BattleResult_HasTileDisplacementRequest(Rs *, s32);
extern s32 BattleResult_HasUnitPlacementRequest(Rs *, s32);
extern void Unit_RecordAbilityFiveOutcome(u32, u32);
extern BattleUnitResultView *Battle_AppendUnitResultNode(BattleActionResultPrefix *, u32, u32);
extern s32 func_02062228(u32, u32);
extern Rec *AbilityData_GetRecord(u32);
extern void Unit_RecordAbilityReflection(u32);
extern void func_020670a8(u32);
extern void Unit_ClearRecordedAbilityReflection(u32);
extern void BattleResult_BuildUnitPresentation(u8 *, void *, Rs *, s32, u32, u32, u32, u32, u32, u32, u32, u32, u32, void *, u32);
extern s32 BattleResult_HasSecondaryPresentationPhase(Rs *, s32);
extern s32 BattleResult_GetOutcomeFlags(Rs *, s32);
extern s32 BattleResult_HasRandomRelocationRequest(Rs *, s32);
extern s32 BattleResult_HasBeyondUnitRelocationRequest(Rs *, s32);
extern s32 BattleResult_HasNearbyRelocationRequest(Rs *, s32);
extern s32 Battle_FindTraversableTileBeyondUnit(u32, u32, u8 *, u8 *);
extern void Battle_ChooseRandomTraversableDestination(u32, u32, u32, u8 *, u8 *);
extern void Battle_FindNearbyTraversableUnitDestination(u32, u32, u32, u32, u8 *, u8 *);
extern void Battle_QueueUnitTileInteractions(u8 *, void *, u32);
extern BattleUnitResultView *Battle_ResolveSelfAbilityEffects(Rs *, u32, u8 *, A *, BattleActionResultPrefix *, u8, u8, u8, u8, s32, s32, void *);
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
static inline s32 flg(u32 h, u32 m)
{
    return (Unit_GetProperty(h, 8) & m) != 0;
}

#define G32(o) (*(u32 *)(g + (o)))
#define G8(o) (*(u8 *)(g + (o)))

u32 Battle_ResolveActionResults(u32 resultListOwner, u8 *battleContextInput, A *actionDescriptorInput, u32 initiatingUnit, u8 sourceTileX, u8 sourceTileY, u16 p6, s32 p7, void *p8, s32 p9, s32 p10, s32 p11, s32 effectValueScaleFx12, s32 p13)
{
    BattleActionResultPrefix *actionResultNode;
    BattleUnitResultView *unitResultNode;
    u32 r6;
    s32 r7;
    s32 k3;
    u16 abilityId;
    A *actionDescriptor = actionDescriptorInput;
    Rs *effectResults;
    u8 *g = battleContextInput;
    Rs effectResultBuffer[4];
    s32 r5;
    u8 positionOverrideWorkspace[0xac];
    B44 buf2c4;
    Rs placementEffectResults[4];
    u8 footprintTileBuffer[12];
    BattleAbilityEffectCalculationInput primaryCalculationInputs;
    BattleAbilityEffectCalculationInput secondaryWeaponCalculationInputs;
    u32 placementUnits[12];
    BattleAbilityEffectCalculationInput untargetedCalculationInputs;
    BattleAbilityEffectCalculationInput selfReactionCalculationInputs;
    BattleAbilityEffectCalculationInput placementCalculationInputs;
    typedef struct { u8 x, y; } Pt;
    struct { u8 q134; u8 q135; s8 q136; s8 q137; u8 q138; u8 q139; u8 q13a; u8 q13b; s16 q13c; u16 q13e; u16 q140; u16 pad142; s32 q144; s32 q148; } q;
    Rec *abilityRecord; u8 *targetTiles; u8 *currentTargetTile; BattleUnitResultView *sc0;
    s32 targetTileCount; s32 targetTileIndex; s32 sb4; s32 selfEffectsProcessed; s32 sac; s32 sa8; s32 sa4; s32 sa0;
    u32 s9c; BattleUnitResultView *selfEffectResultNode; s32 s94; s32 resourceValueBeforeCost; u32 resultAnimationId; u32 emptyResultAnimationId; u32 pendingReflectionUnit; s32 s80; u8 targetUnitTileX; u8 targetUnitTileY;
    s32 s74; s32 s70; s32 s6c; s32 reflectionRequested; s32 fadeOutRequested; u32 positionOverrideOriginalUnit; s32 s5c; s32 s58;
    s32 placementUnitCount; u8 *placementUnitSlot; u32 s4c; u16 s48; u32 s44; s32 s40; s32 s3c; s32 s38; s32 s34;
    s32 i;
    u32 cnt;

    MI_CpuFill8(positionOverrideWorkspace, 0, 0xac);
    s9c = 0;
    selfEffectResultNode = 0;
    actionResultNode = Battle_AppendActionResultNode(resultListOwner);
    actionResultNode->f30 = p6;
    actionResultNode->f2c = 0;
    if (actionDescriptor->b12) actionResultNode->f2c |= 0x40;
    actionResultNode->f35 = 0;
    if (p7 == 0 && initiatingUnit != 0) Unit_SetFlag(initiatingUnit, 0xe, 0);
    Battle_ConfigureAbilityCalculationFlags(g, initiatingUnit, actionDescriptor->b13, p9, p13, (u16)actionDescriptor->fc);
    if (p9 != 0) actionResultNode->f2c |= 1;
    if (p11 != 0) actionResultNode->f2c |= 4;
    actionResultNode->actionDescriptor = *actionDescriptor;
    if (actionDescriptor->f8 == 0) {
        actionResultNode->actingUnit = initiatingUnit;
    } else {
        s32 hx;
        s32 hy;
        actionResultNode->actingUnit = actionDescriptor->f8;
        hx = (u8)Unit_GetBattleSlotProperty(actionResultNode->actingUnit, 0x2e);
        hy = (u8)Unit_GetBattleSlotProperty(actionResultNode->actingUnit, 0x2f);
        Unit_SetBattleDirectionIfAllowed(initiatingUnit, Dir_FromDelta((s8)((s8)hx - (s8)sourceTileX), (s8)((s8)hy - (s8)sourceTileY)));
        sourceTileX = hx;
        sourceTileY = hy;
    }
    actionResultNode->primaryWeaponId = Unit_GetNthWeapon(actionResultNode->actingUnit, 0);
    if (Battle_HasWeaponAttackAreaExpansion(initiatingUnit, (u16)actionDescriptor->fc, actionResultNode->primaryWeaponId) != 0) actionResultNode->f2c |= 0x20;
    actionResultNode->actorStateAnimationId = Unit_GetStateAnimationId(actionResultNode->actingUnit);
    if (p7 == 0 && !flg(actionResultNode->actingUnit, 0x10)) {
        u32 hh = actionResultNode->actingUnit;
        s32 f6 = 0;
        s32 f7 = 0;
        if (!flg(hh, 1)) {
            if (!flg(hh, 4)) f7 = 1;
        }
        if (f7 != 0) {
            if (!flg(hh, 0x20)) f6 = 1;
        }
        if (f6 != 0) {
            if (Ability_GetInventoryItemId(actionDescriptor->fc) != 0) {
                Inventory_AdjustQuantity(Ability_GetInventoryItemId(actionDescriptor->fc), -1);
            } else if (actionDescriptor->f14 == 6) {
                Inventory_AdjustQuantity(actionDescriptor->t18.half, -1);
            }
            if (actionDescriptor->f14 == 7) SaveData_AdjustBoundedIntCounter(-(s32)actionDescriptor->t18.word);
        }
    }
    r5 = actionDescriptor->x;
    r6 = actionDescriptor->y;
    if (actionDescriptor->kind == 0xc || flg(actionResultNode->actingUnit, 0x20) || actionDescriptor->b11) {
        actionResultNode->f35 = 5;
        actionResultNode->facingDirection = Unit_GetBattleSlotProperty(actionResultNode->actingUnit, 0x30);
        if (actionDescriptor->b11) actionResultNode->f35 = 6;
    } else {
        if (actionDescriptor->kind != 0) {
            if (Battle_CollectUnitFootprintTargetTiles(footprintTileBuffer, actionResultNode->actingUnit, sourceTileX, sourceTileY, actionDescriptor->kind) != 0) {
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
    if (p7 == 0) Unit_SetBattleDirectionIfAllowed(actionResultNode->actingUnit, actionResultNode->facingDirection);
    sac = 0;
    if (p13 != 0) {
        actionResultNode->f35 = 7;
        actionResultNode->actionDescriptor.fc = 0x31f;
        actionResultNode->actionDescriptor.f10 = sac;
        sac = 1;
    }
    abilityId = (u16)actionResultNode->actionDescriptor.fc;
    abilityRecord = AbilityData_GetRecord(abilityId);
    if ((actionDescriptor->kind == 4 && Battle_GetPreviousActionResultNode(resultListOwner, actionResultNode) != 0) || actionDescriptor->b10) {
        targetTileCount = Battle_CountActionUnitEntries(Battle_GetPreviousActionResultNode(resultListOwner, actionResultNode));
        sac = 1;
    } else if (actionDescriptor->kind != 0 && actionDescriptor->kind != 0xc) {
        targetTileCount = Battle_CollectUnitFootprintTargetTiles(0, actionResultNode->actingUnit, sourceTileX, sourceTileY, actionDescriptor->kind);
    } else {
        targetTileCount = Battle_BuildAbilityTileList(0, actionResultNode->actingUnit, actionResultNode->primaryWeaponId, (u16)actionDescriptor->fc, (actionDescriptor->b11 ? 0x20 : 0) | 1, sourceTileX, sourceTileY, (s8)actionResultNode->actionDescriptor.x, (s8)actionResultNode->actionDescriptor.y);
    }
    targetTiles = Mem_AllocHeap5(targetTileCount << 1);
    if ((actionDescriptor->kind == 4 && Battle_GetPreviousActionResultNode(resultListOwner, actionResultNode) != 0) || actionDescriptor->b10) {
        s44 = Battle_GetPreviousActionResultNode(resultListOwner, actionResultNode);
        i = 0;
        goto c77b14;
    b77ad4:
        {
            Item *previousActionUnitEntry = Battle_GetActionUnitEntryByIndex(s44, i);
            ((Pt *)targetTiles)[i].x = Unit_GetBattleSlotProperty(previousActionUnitEntry->f10, 0x2e);
            ((Pt *)targetTiles)[i].y = Unit_GetBattleSlotProperty(previousActionUnitEntry->f10, 0x2f);
        }
        i++;
    c77b14:
        if (i < targetTileCount) goto b77ad4;
    } else if (actionDescriptor->kind != 0 && actionDescriptor->kind != 0xc) {
        Battle_CollectUnitFootprintTargetTiles(targetTiles, actionResultNode->actingUnit, sourceTileX, sourceTileY, actionDescriptor->kind);
    } else {
        Battle_BuildAbilityTileList(targetTiles, actionResultNode->actingUnit, actionResultNode->primaryWeaponId, (u16)actionDescriptor->fc, (actionDescriptor->b11 ? 0x20 : 0) | 1, sourceTileX, sourceTileY, (s8)actionResultNode->actionDescriptor.x, (s8)actionResultNode->actionDescriptor.y);
    }
    if (Ability_HasBeyondUnitRelocationOperation((u16)actionDescriptor->fc) != 0) {
        Dir_ShufflePositions(targetTiles, targetTileCount);
        targetTileCount = Battle_FindEligibleAbilityTargetTile(actionResultNode->actingUnit, targetTiles, targetTiles, targetTileCount, g, (u16)actionDescriptor->fc);
    }
    if (p10 != 0) {
        if (targetTileCount > 0) targetTileCount = 1;
    } else if (p7 == 0 && Ability_UsesRandomUnitTargetSelection((u16)actionDescriptor->fc) != 0) {
        Dir_ShufflePositions(targetTiles, targetTileCount);
        r5 = 0;
        goto c77ca8;
    b77c50:
        {
            u32 t = Unit_FindAtTile(((Pt *)targetTiles)[r5].x, ((Pt *)targetTiles)[r5].y);
            if (t != 0 && Battle_GetAbilityTargetResultClass(g, abilityId, actionResultNode->actingUnit, t) != 0) {
                *(Pt *)targetTiles = ((Pt *)targetTiles)[r5];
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
    if (actionDescriptor->kind == 4) {
        s44 = Battle_GetPreviousActionResultNode(resultListOwner, actionResultNode);
    } else if (p13 == 0) {
        s44 = selfEffectsProcessed;
    } else {
        s44 = Battle_GetPreviousActionResultNode(resultListOwner, actionResultNode);
    }
    if (Battle_GetAbilityTargetResultClass(g, (u16)actionDescriptor->fc, initiatingUnit, 0) == 3) {
        u16 fcid;
        u32 hh;
        s32 vx;
        s32 vy;
        s32 j;
        Battle_ApplyAbilityResourceCost(g, actionDescriptor, actionResultNode, p13, p7);
        fcid = (u16)actionResultNode->actionDescriptor.fc;
        vy = actionResultNode->actionDescriptor.y;
        vx = actionResultNode->actionDescriptor.x;
        hh = actionResultNode->actingUnit;
        MI_CpuFill8(&untargetedCalculationInputs, 0, 0x1c);
        untargetedCalculationInputs.sourceUnit = hh;
        untargetedCalculationInputs.sourceTileX = sourceTileX;
        untargetedCalculationInputs.sourceTileY = sourceTileY;
        untargetedCalculationInputs.targetTileX = vx;
        untargetedCalculationInputs.targetTileY = vy;
        untargetedCalculationInputs.effectValueScaleFx12 = effectValueScaleFx12;
        untargetedCalculationInputs.targetUnit = 0;
        untargetedCalculationInputs.f0 = p7;
        untargetedCalculationInputs.f1 = 1;
        untargetedCalculationInputs.f2 = 0;
        untargetedCalculationInputs.f3 = 0;
        untargetedCalculationInputs.f4 = 0;
        untargetedCalculationInputs.battleContext = (u32)g;
        untargetedCalculationInputs.abilityId = fcid;
        untargetedCalculationInputs.h1 = fcid;
        cnt = Battle_CalculateAbilityEffectResults(effectResultBuffer, &untargetedCalculationInputs);
        actionResultNode->f35 = 0xb;
        j = 0;
        goto c77e38;
    b77e14:
        if (effectResultBuffer[j].f0 & 0x40000) {
            actionResultNode->f36 = effectResultBuffer[j].f8 | (G32(0xc4f0) << 8);
        }
        j++;
    c77e38:
        if (j < (s32)cnt) goto b77e14;
        Battle_AppendResultNotifications(resultListOwner, effectResultBuffer, cnt, actionResultNode->actingUnit, 0);
        Mem_Free(targetTiles);
        return 0;
    }
    if (actionResultNode->actionDescriptor.fc == 0x15f) {
        actionResultNode->f36 = Battle_SelectRandomReplacementAbilityId();
        actionResultNode->f2c |= 0x10;
        abilityId = actionResultNode->f36;
    }
    if (Ability_UsesTileItemCollectionEffect((u16)actionResultNode->actionDescriptor.fc) != 0) {
        MI_CpuFill8(effectResultBuffer, 0, 0xb0);
        Battle_ApplyAbilityResourceCost(g, actionDescriptor, actionResultNode, p13, p7);
        effectResultBuffer[0].f8 = BattleMapObject_SelectTileItemAndRequestInventoryIncrement(g + 0xc728, actionDescriptor->x, actionDescriptor->y, actionResultNode->actingUnit);
        effectResultBuffer[0].f0 = 0x40;
        Battle_AppendResultNotifications(resultListOwner, effectResultBuffer, 1, actionResultNode->actingUnit, 0);
        actionResultNode->f35 = 0xa;
        Mem_Free(targetTiles);
        return 0;
    }
    if (actionDescriptor->kind == 0 && abilityRecord->b11 != 0) {
        Battle_ApplyTemporaryUnitPositionOverrides(g, positionOverrideWorkspace, actionResultNode->actingUnit, targetTiles, targetTileCount, abilityId);
    }
    resourceValueBeforeCost = Battle_ApplyAbilityResourceCost(g, actionDescriptor, actionResultNode, p13, p7);
    if (resourceValueBeforeCost < 0) {
        Battle_ReleaseActionResultNode(resultListOwner, actionResultNode);
        Mem_Free(targetTiles);
        return 0;
    }
    sa0 = (s16)abs(resourceValueBeforeCost - Unit_GetProperty(actionResultNode->actingUnit, 0x1f));
    targetTileIndex = 0;
    goto c79aa0;
b77ff8:
    sa8 = 0;
    r6 = -1;
    pendingReflectionUnit = 0;
    sb4 = Battle_FindFirstResultUnitSlot(s44, positionOverrideWorkspace);
    effectResults = effectResultBuffer;
    goto c79a70;
b780e8:
    r5 = 0;
    if (pendingReflectionUnit == 0) {
        r6 = Battle_GetUnitTableEntry(sb4);
        if (flg(r6, 0x20)) goto n79a58;
        if (r6 == actionResultNode->actingUnit && p13 == 0 && !actionDescriptor->b11 && Battle_HasWeaponAttackAreaExpansion(actionResultNode->actingUnit, (u16)actionDescriptor->fc, actionResultNode->primaryWeaponId) == 0
             && abilityRecord->b1 == 0 && p10 == 0 && !actionDescriptor->b8 && !actionDescriptor->b15) goto n79a58;
        targetUnitTileX = (u8)Unit_GetBattleSlotProperty(r6, 0x2e);
        targetUnitTileY = (u8)Unit_GetBattleSlotProperty(r6, 0x2f);
        if (Unit_FootprintContainsTile(r6, targetUnitTileX, targetUnitTileY, currentTargetTile[0], currentTargetTile[1]) == 0) goto n79a58;
        if (BattleResult_HasUnitOutsideReflectionFollowup(actionResultNode, r6) != 0) goto n79a58;
    } else {
        sb4 = r6;
        r6 = pendingReflectionUnit;
        pendingReflectionUnit = r5;
        r5 = 1;
        targetUnitTileX = (u8)Unit_GetBattleSlotProperty(r6, 0x2e);
        targetUnitTileY = (u8)Unit_GetBattleSlotProperty(r6, 0x2f);
    }
    sa4 = 0;
    s74 = Battle_UsesItemArcTargetResolution(actionResultNode->primaryWeaponId, abilityId);
    if (p13 != 0 || actionDescriptor->kind != 0) s74 = 0;
    if (s74 != 0) {
        BattleVisual_TryBuildItemArcBetweenUnits(actionResultNode->actingUnit, r6, actionResultNode->primaryWeaponId, &buf2c4);
        r6 = buf2c4.w[14];
    } else {
        MI_CpuFill8(&buf2c4, 0, 0x44);
    }
    positionOverrideOriginalUnit = Battle_FindPositionOverrideOriginalUnit(positionOverrideWorkspace, r6);
    reflectionRequested = 0;
    if (actionDescriptor->b1 == 0 && r5 == 0 && abilityRecord->b7 != 0 && Unit_CanReflectAbilities(r6) != 0 && Unit_IgnoresAbilityReflection(actionResultNode->actingUnit) == 0) {
        reflectionRequested = 1;
        pendingReflectionUnit = actionResultNode->actingUnit;
    }
    resultAnimationId = Unit_GetAbilityResultAnimationId(r6, abilityId);
    emptyResultAnimationId = Unit_GetAbilityEmptyResultAnimationId(r6, abilityId);
    G8(0xc937) = 0;
    if (actionDescriptor->kind == 4 && actionDescriptor->b2 == 0) {
        if (Unit_GetNthWeapon(actionResultNode->actingUnit, 1) != 0) G8(0xc937) = 1;
    }
    s38 = func_020621f8(r6);
    s34 = Unit_TestFlagSafe(r6, 2);
    fadeOutRequested = 0;
    MI_CpuFill8(effectResults, 0, 0xb0);
    s70 = 0;
    if (r6 == 0) {
        r7 = 0;
        goto l78690;
    }
    r7 = 0;
    if (positionOverrideOriginalUnit != 0) {
        if (Battle_GetAbilityTargetResultClass(g, abilityId, actionResultNode->actingUnit, positionOverrideOriginalUnit) == 0) goto n79a58;
    }
    s5c = Battle_GetAbilityTargetResultClass(g, abilityId, actionResultNode->actingUnit, r6);
    if (reflectionRequested != 0) {
        if (s5c == 0) {
            pendingReflectionUnit = 0;
            goto n79a58;
        }
    }
    if (reflectionRequested == 0) {
        u32 hh;
        s8 sy;
        s8 sx;
        if (actionDescriptor->b8 != 0 || positionOverrideOriginalUnit != 0 || actionDescriptor->b15) s40 = 1;
        else s40 = 0;
        hh = actionResultNode->actingUnit;
        MI_CpuFill8(&primaryCalculationInputs, 0, 0x1c);
        primaryCalculationInputs.sourceUnit = hh;
        primaryCalculationInputs.battleContext = (u32)g;
        primaryCalculationInputs.targetUnit = r6;
        primaryCalculationInputs.abilityId = abilityId;
        primaryCalculationInputs.sourceTileX = sourceTileX;
        primaryCalculationInputs.sourceTileY = sourceTileY;
        primaryCalculationInputs.effectValueScaleFx12 = effectValueScaleFx12;
        primaryCalculationInputs.targetTileX = sx = targetUnitTileX;
        primaryCalculationInputs.targetTileY = sy = targetUnitTileY;
        primaryCalculationInputs.f0 = p7;
        primaryCalculationInputs.f1 = (positionOverrideOriginalUnit == 0 && p9 == 0) ? 1 : 0;
        primaryCalculationInputs.f2 = 0;
        primaryCalculationInputs.f3 = (s5c == 2 || sac != 0) ? 1 : 0;
        primaryCalculationInputs.h1 = abilityId;
        primaryCalculationInputs.f4 = s40;
        primaryCalculationInputs.f6 = actionDescriptor->b8;
        primaryCalculationInputs.f7 = actionDescriptor->b14;
        primaryCalculationInputs.f8 = (u8)p13;
        if (p9 != 0) primaryCalculationInputs.f5 = 1;
        s94 = Battle_CheckReactionAbilityFromUnitFlags(actionResultNode->actingUnit, r6, sourceTileX, sourceTileY, sx, sy, abilityId, &q.q140);
        r7 = Battle_CalculateAbilityEffectResults(effectResults, &primaryCalculationInputs);
        sa4 |= func_020763e4(effectResults, r7);
        if (r7 == 0) {
            if (positionOverrideOriginalUnit != 0) {
                r7 = 1;
                MI_CpuFill8(effectResults, 0, 0xb0);
            } else {
                if ((sac != 0 || r5 != 0) == 0) goto n79a58;
                primaryCalculationInputs.f3 = 1;
                r7 = Battle_CalculateAbilityEffectResults(effectResults, &primaryCalculationInputs);
                sa4 |= func_020763e4(effectResults, r7);
            }
        }
    }
l78690:
    if (func_02076354(effectResults, r7) != 0) s70 = 1;
    if (func_0207631c(effectResults, r7) != 0) s6c = 1;
    if (BattleResult_HasFadeOutRequest(effectResults, r7) != 0) fadeOutRequested = 1;
    sa8 |= BattleResult_HasDropQueryOverride(effectResults, r7);
    s80 = actionDescriptor->b9;
    if (p9 != 0 && p6 == 0x349) goto l78730;
    if (BattleResult_HasTileDisplacementRequest(effectResults, r7) == 0) goto l78744;
l78730:
    s80 = 1;
    s9c |= 1;
l78744:
    if (r6 != 0) Unit_RecordAbilityFiveOutcome(r6, abilityId);
    unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 0, 0);
    unitResultNode->reflectionRequested = reflectionRequested;
    *(B44 *)((u8 *)unitResultNode + 0x1c) = buf2c4;
    unitResultNode->unit = r6;
    unitResultNode->positionOverrideOriginalUnit = positionOverrideOriginalUnit;
    unitResultNode->itemArcActive = s74;
    unitResultNode->presentationCount = 0;
    unitResultNode->targetTileX = currentTargetTile[0];
    unitResultNode->targetTileY = currentTargetTile[1];
    if (r6 != 0) unitResultNode->facingDirection = (u8)Unit_GetBattleSlotProperty(r6, 0x30);
    if (reflectionRequested != 0) {
        if (r6 != 0 && actionResultNode->actingUnit != 0 && func_02062228(actionResultNode->actingUnit, r6) != 0) {
            Unit_RecordAbilityReflection(r6);
            func_020670a8(actionResultNode->actingUnit);
        }
        unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
        goto l7926c;
    }
    if (r6 != 0 && Unit_CanReflectAbilities(r6) == 0) Unit_ClearRecordedAbilityReflection(r6);
    unitResultNode->u.el[0].f6 = Unit_GetNthWeapon(actionResultNode->actingUnit, G8(0xc937));
    BattleResult_BuildUnitPresentation(g, unitResultNode->u.el, effectResults, r7, resultAnimationId, emptyResultAnimationId, 0, 0, p13 ? 0 : actionResultNode->actingUnit, r6, unitResultNode->u.el[0].f6, abilityId, actionDescriptor->kind, p8, 1);
    Battle_AppendResultNotifications(resultListOwner, effectResults, r7, actionResultNode->actingUnit, r6);
    sc0 = (BattleUnitResultView *)((u8 *)unitResultNode + 0x98);
    unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
    if (BattleResult_HasSecondaryPresentationPhase(effectResults, r7) != 0) {
        BattleResult_BuildUnitPresentation(g, sc0, effectResults, r7, resultAnimationId, emptyResultAnimationId, 0, 1, p13 ? 0 : actionResultNode->actingUnit, r6, ((u16 *)sc0)[3], abilityId, actionDescriptor->kind, p8, 1);
        sc0 = (BattleUnitResultView *)((u8 *)sc0 + 0x38);
        unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
    }
    q.q144 = BattleResult_GetOutcomeFlags(effectResults, r7);
    if (p7 == 0) {
        if (BattleResult_HasRandomRelocationRequest(effectResults, r7) != 0 || BattleResult_HasBeyondUnitRelocationRequest(effectResults, r7) != 0) {
            if (BattleResult_HasBeyondUnitRelocationRequest(effectResults, r7) != 0) {
                if (Battle_FindTraversableTileBeyondUnit(actionResultNode->actingUnit, r6, &q.q13b, &q.q13a) == 0) {
                    q.q13b = Unit_GetBattleSlotProperty(r6, 0x2e);
                    q.q13a = Unit_GetBattleSlotProperty(r6, 0x2f);
                }
            } else {
                u32 tx = Unit_GetBattleSlotProperty(r6, 0x2e);
                u32 ty = Unit_GetBattleSlotProperty(r6, 0x2f);
                Battle_ChooseRandomTraversableDestination(r6, (u8)tx, (u8)ty, &q.q13b, &q.q13a);
            }
            unitResultNode->b5 = 1;
            unitResultNode->u.tail.f174 = q.q13b;
            unitResultNode->u.tail.f175 = q.q13a;
            {
                u8 *rr = (u8 *)Unit_GetProperty(r6, 1);
                rr[8] = q.q13b;
                rr[9] = q.q13a;
            }
            Battle_QueueUnitTileInteractions(g, p8, r6);
        }
    }
    if (p7 == 0 && BattleResult_HasNearbyRelocationRequest(effectResults, r7) != 0) {
        u32 tx = Unit_GetBattleSlotProperty(r6, 0x2e);
        u32 ty = Unit_GetBattleSlotProperty(r6, 0x2f);
        Battle_FindNearbyTraversableUnitDestination(actionResultNode->actingUnit, r6, (u8)tx, (u8)ty, &q.q139, &q.q138);
        unitResultNode->b5 = 1;
        unitResultNode->u.tail.f174 = q.q139;
        unitResultNode->u.tail.f175 = q.q138;
        {
            u8 *rr = (u8 *)Unit_GetProperty(r6, 1);
            rr[8] = q.q139;
            rr[9] = q.q138;
        }
        Battle_QueueUnitTileInteractions(g, p8, r6);
    }
    if (selfEffectsProcessed == 0) {
        selfEffectsProcessed = 1;
        selfEffectResultNode = Battle_ResolveSelfAbilityEffects(effectResults + r7, resultListOwner, g, actionDescriptor, actionResultNode, sourceTileX, sourceTileY, targetUnitTileX, targetUnitTileY, p7, 0, p8);
    }
    if (abilityRecord->b21 != 0 && Unit_GetNthWeapon(actionResultNode->actingUnit, 1) != 0) {
        s8 sy;
        s8 sx;
        if (r6 == 0) {
            resultAnimationId = 0xff;
            emptyResultAnimationId = 0xff;
        } else {
            resultAnimationId = Unit_GetAbilityResultAnimationId(r6, abilityId);
            emptyResultAnimationId = Unit_GetAbilityEmptyResultAnimationId(r6, abilityId);
        }
        G8(0xc937) = 1;
        if (actionDescriptor->kind == 4 && actionDescriptor->b2 != 0) G8(0xc937) = 0;
        ((u16 *)sc0)[3] = Unit_GetNthWeapon(actionResultNode->actingUnit, G8(0xc937));
        if (r6 == 0) {
            r7 = 0;
            goto l78fc0;
        }
        if (positionOverrideOriginalUnit == 0) {
            targetUnitTileX = (u8)Unit_GetBattleSlotProperty(r6, 0x2e);
            targetUnitTileY = (u8)Unit_GetBattleSlotProperty(r6, 0x2f);
        }
        if (actionDescriptor->b8 != 0 || positionOverrideOriginalUnit != 0) s3c = 1; else s3c = 0;
        if (sac != 0 || func_020621f8(r6) != 0 || Unit_TestFlagSafe(r6, 2) != 0) r7 = 1; else r7 = 0;
        s4c = actionResultNode->actingUnit;
        MI_CpuFill8(&secondaryWeaponCalculationInputs, 0, 0x1c);
        secondaryWeaponCalculationInputs.battleContext = (u32)g;
        secondaryWeaponCalculationInputs.sourceUnit = s4c;
        secondaryWeaponCalculationInputs.targetUnit = r6;
        secondaryWeaponCalculationInputs.abilityId = abilityId;
        secondaryWeaponCalculationInputs.sourceTileX = sourceTileX;
        secondaryWeaponCalculationInputs.sourceTileY = sourceTileY;
        secondaryWeaponCalculationInputs.effectValueScaleFx12 = effectValueScaleFx12;
        secondaryWeaponCalculationInputs.targetTileX = sx = targetUnitTileX;
        secondaryWeaponCalculationInputs.targetTileY = sy = targetUnitTileY;
        secondaryWeaponCalculationInputs.f0 = p7;
        secondaryWeaponCalculationInputs.f1 = (positionOverrideOriginalUnit == 0 && p9 == 0) ? 1 : 0;
        secondaryWeaponCalculationInputs.h1 = abilityId;
        secondaryWeaponCalculationInputs.f2 = 0;
        secondaryWeaponCalculationInputs.f3 = r7;
        secondaryWeaponCalculationInputs.f4 = s3c;
        secondaryWeaponCalculationInputs.f6 = actionDescriptor->b8;
        secondaryWeaponCalculationInputs.f7 = actionDescriptor->b14;
        secondaryWeaponCalculationInputs.f8 = (u8)p13;
        if (p9 != 0) secondaryWeaponCalculationInputs.f5 = 1;
        s94 = Battle_CheckReactionAbilityFromUnitFlags(actionResultNode->actingUnit, r6, sourceTileX, sourceTileY, sx, sy, abilityId, &q.q140);
        r7 = Battle_CalculateAbilityEffectResults(effectResults, &secondaryWeaponCalculationInputs);
        sa4 |= func_020763e4(effectResults, r7);
        if (func_02076354(effectResults, r7) != 0) s70 = 1;
        if (func_0207631c(effectResults, r7) != 0) s6c = 1;
        if (BattleResult_HasFadeOutRequest(effectResults, r7) != 0) fadeOutRequested = 1;
        if (BattleResult_HasTileDisplacementRequest(effectResults, r7) != 0) {
            s80 = 1;
            s9c |= 1;
        }
    l78fc0:
        G8(0xc937) = 0;
        BattleResult_BuildUnitPresentation(g, sc0, effectResults, r7, resultAnimationId, emptyResultAnimationId, 0, 0, p13 ? 0 : actionResultNode->actingUnit, r6, ((u16 *)sc0)[3], abilityId, actionDescriptor->kind, p8, 1);
        Battle_AppendResultNotifications(resultListOwner, effectResults, r7, actionResultNode->actingUnit, r6);
        q.q148 = BattleResult_GetOutcomeFlags(effectResults, r7);
        unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
        if (p13 != 0) actionResultNode->f35 = 8; else actionResultNode->f35 = 1;
    }
    if (actionDescriptor->b2 == 0 && positionOverrideOriginalUnit == 0 && (p7 == 0 || actionDescriptor->b9) && s80 != 0 && BattleResult_HasNonemptyUnitPresentations(unitResultNode) != 0) {
        s70 |= Battle_TryDisplaceUnitAndApplyHeightChangeEffects(g, sourceTileX, sourceTileY, (u16)actionDescriptor->fc, actionResultNode->actingUnit, r6, unitResultNode, p8, p7, actionResultNode->facingDirection, p13, p9, positionOverrideWorkspace);
    }
    if (positionOverrideOriginalUnit == 0) {
        targetUnitTileX = (u8)Unit_GetBattleSlotProperty(r6, 0x2e);
        targetUnitTileY = (u8)Unit_GetBattleSlotProperty(r6, 0x2f);
    }
    if (s38 == 0 && func_020621f8(r6) != 0) s38 = 1; else s38 = 0;
    if (s34 == 0 && Unit_TestFlagSafe(r6, 2) != 0) s34 = 1; else s34 = 0;
    if (s38 != 0 || s34 != 0 || fadeOutRequested != 0) {
        Battle_AppendUnitStateChangeRecord(r6, s34, fadeOutRequested, s70, s6c, 0, sa8, p8);
    }
    if (r6 == 0 || s34 != 0 || s38 != 0) {
        unitResultNode->stateAnimationId = 0xff;
    } else {
        unitResultNode->stateAnimationId = Unit_GetStateAnimationId(r6);
    }
l7926c:
    if (positionOverrideOriginalUnit == 0 && p9 == 0 && r6 != 0) {
        r7 = Battle_CheckReactionAbilityFromUnitFlags(actionResultNode->actingUnit, r6, sourceTileX, sourceTileY, (s8)targetUnitTileX, (s8)targetUnitTileY, abilityId, &q.q13e);
        if (Ability_UsesCurrentUnitFlagsForReactionCheck(q.q13e) != 0) {
            if (!(s94 != 0 && r7 != 0)) r7 = 0;
        }
        if (p13 != 0) {
            if (Ability_IsAllowedForFallbackReaction(q.q13e) == 0) r7 = 0;
        }
        {
            s32 okv = r7;
            r7 = BattleResult_SumPresentationValueChanges(unitResultNode, &q.q13c);
            if (okv == 0) goto n79a58;
        }
        s58 = 0;
        switch (q.q13e) {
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
            if (sa4 == 0 && q.q13e == 0x34a) goto n79a14;
            if (r7 <= 0) goto n79a14;
            if (q.q13e == 0x344) r7 = (s16)sa0;
            Battle_QueueUnitFollowupAction(p8, actionResultNode->actingUnit, r6, q.q13e, (u16)actionResultNode->actionDescriptor.fc, (u16)actionResultNode->actionDescriptor.f10, r7);
            goto n79a14;
        case 0x339:
            BattleResult_SetAllPresentationAnimationIds(unitResultNode, 0x1f);
            unitResultNode->facingDirection = Dir_FromDelta((s8)(sourceTileX - targetUnitTileX), (s8)(sourceTileY - targetUnitTileY));
            unitResultNode->u.el[0].f8 |= 0x100;
            {
                s32 k;
                k = 0;
                goto c79488;
            b79488:
                unitResultNode->u.el[k].f4 = 0;
                k++;
            c79488:
                if (k < unitResultNode->presentationCount) goto b79488;
            }
            if (flg(actionResultNode->actingUnit, 1)) {
                if (!flg(r6, 1)) {
                    O8 *bk = (O8 *)Mem_AllocHeap5Tail(0x20);
                    MI_CpuFill8(bk, 0, 0x20);
                    *(u16 *)((u8 *)bk + 0x10) = actionDescriptor->t18.half;
                    *(u8 *)((u8 *)bk + 0x1c) = 0;
                    *(u32 *)(resultListOwner + 0x18) = List_Append(*(u32 *)(resultListOwner + 0x18), bk);
                }
            }
            if (!flg(r6, 1)) Inventory_AdjustQuantity(actionDescriptor->t18.half, 1);
            s58 = 1;
            goto n79a14;
        case 0x347:
            if (r7 <= 0) goto n79a14;
        case 0x33a:
        case 0x33b:
        case 0x345:
            if (q.q13e == 0x345) {
                if (!(r7 > 0 && q.q13c > 0)) goto n79a14;
                unitResultNode->u.el[0].f4 |= 0x200;
            }
            BattleResult_SetAllPresentationAnimationIds(unitResultNode, 0x17);
            s58 = 1;
            goto n79a14;
        case 0x33c:
            BattleResult_SetAllPresentationAnimationIds(unitResultNode, 0x16);
            unitResultNode->u.el[0].f4 |= 0x200;
        case 0x33d:
        case 0x33f:
        case 0x340:
            if (q.q13e == 0x33f) {
                if (BattleResult_HasNonemptyUnitPresentations(unitResultNode) == 0) goto n79a14;
            }
        case 0x349:
            Battle_QueueUnitFollowupAction(p8, actionResultNode->actingUnit, r6, q.q13e, (u16)actionResultNode->actionDescriptor.fc, (u16)actionResultNode->actionDescriptor.f10, r7);
            goto n79a14;
        case 0x33e:
            actionResultNode->f2c |= 2;
            BattleResult_SetAllPresentationAnimationIds(unitResultNode, 0x20);
            r7 = actionResultNode->actingUnit;
            s48 = actionResultNode->actionDescriptor.fc;
            MI_CpuFill8(&selfReactionCalculationInputs, 0, 0x1c);
            selfReactionCalculationInputs.battleContext = (u32)g;
            selfReactionCalculationInputs.sourceUnit = r7;
            selfReactionCalculationInputs.targetUnit = r7;
            selfReactionCalculationInputs.abilityId = s48;
            selfReactionCalculationInputs.h1 = s48;
            selfReactionCalculationInputs.sourceTileX = sourceTileX;
            selfReactionCalculationInputs.sourceTileY = sourceTileY;
            selfReactionCalculationInputs.targetTileX = (s8)sourceTileX;
            selfReactionCalculationInputs.targetTileY = (s8)sourceTileY;
            selfReactionCalculationInputs.effectValueScaleFx12 = effectValueScaleFx12;
            selfReactionCalculationInputs.f0 = p7;
            selfReactionCalculationInputs.f1 = 0;
            selfReactionCalculationInputs.f2 = 0;
            selfReactionCalculationInputs.f3 = 0;
            selfReactionCalculationInputs.f4 = 0;
            r7 = Battle_CalculateAbilityEffectResults(effectResults, &selfReactionCalculationInputs);
            unitResultNode->facingDirection = Dir_FromDelta((s8)(sourceTileX - targetUnitTileX), (s8)(sourceTileY - targetUnitTileY));
            unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 0, 1);
            unitResultNode->facingDirection = actionResultNode->facingDirection;
            *(B44 *)((u8 *)unitResultNode + 0x1c) = buf2c4;
            unitResultNode->unit = actionResultNode->actingUnit;
            unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
            unitResultNode->itemArcActive = s74;
            *(B16 *)((u8 *)unitResultNode + 0x1c) = *(B16 *)((u8 *)&buf2c4 + 0x20);
            *(B16 *)((u8 *)unitResultNode + 0x3c) = *(B16 *)&buf2c4;
            resultAnimationId = Unit_GetAbilityResultAnimationId(actionResultNode->actingUnit, (u16)actionResultNode->actionDescriptor.fc);
            emptyResultAnimationId = Unit_GetAbilityEmptyResultAnimationId(actionResultNode->actingUnit, (u16)actionResultNode->actionDescriptor.fc);
            unitResultNode->u.el[0].f6 = Unit_GetNthWeapon(actionResultNode->actingUnit, 0);
            BattleResult_BuildUnitPresentation(g, unitResultNode->u.el, effectResults, r7, resultAnimationId, emptyResultAnimationId, 0, 0, 0, actionResultNode->actingUnit, 0, 0, 0, p8, 1);
            s70 = 0;
            if (func_02076354(effectResults, r7) != 0) s70 = 1;
            if (func_0207631c(effectResults, r7) != 0) s6c = 1;
            if (BattleResult_HasTileDisplacementRequest(effectResults, r7) != 0) {
                Dir_GetDelta(actionResultNode->facingDirection, &q.q137, &q.q136);
                q.q137 *= -1;
                q.q136 *= -1;
                s70 |= Battle_TryDisplaceUnitAndApplyHeightChangeEffects(g, targetUnitTileX, targetUnitTileY, 0x31f, r6, actionResultNode->actingUnit, unitResultNode, p8, p7, Dir_FromDelta(q.q137, q.q136), 0, 1, positionOverrideWorkspace);
            }
            if (func_020621f8(actionResultNode->actingUnit) != 0 || Unit_TestFlagSafe(actionResultNode->actingUnit, 2) != 0) {
                Battle_AppendUnitStateChangeRecord(actionResultNode->actingUnit, Unit_TestFlagSafe(actionResultNode->actingUnit, 2), 0, s70, s6c, 0, 0, p8);
            }
            s58 = 1;
            goto n79a14;
        case 0x342:
            Battle_QueueUnitFollowupAction(p8, actionResultNode->actingUnit, r6, q.q13e, (u16)actionResultNode->actionDescriptor.fc, (u16)actionResultNode->actionDescriptor.f10, r7);
            goto n79a14;
        default:
            break;
        }
    n79a14:
        if (s58 != 0 && p7 == 0) {
            if (BattleScript_CallUnitOutcomeHook(g + 0x94 + 0xc400, r6) != 0) {
                G32(0xc930) |= 8;
            }
        }
    }
n79a58:
    r6 = sb4;
    sb4 = Battle_FindNextResultUnitSlot(s44, r6, positionOverrideWorkspace);
c79a70:
    if (sb4 >= 0) goto b780e8;
    if (pendingReflectionUnit != 0) goto b780e8;
    targetTileIndex = targetTileIndex + 1;
    currentTargetTile = currentTargetTile + 2;
c79aa0:
    if (targetTileIndex < targetTileCount) goto b77ff8;
    if (Ability_UsesTargetModeEighteen(abilityId) != 0) {
        s32 nn;
        Dir_ShufflePositions(targetTiles, targetTileCount);
        nn = targetTileCount;
        if (targetTileCount > 3) nn = 3;
        currentTargetTile = targetTiles;
        k3 = 0;
        goto c79b6c;
    b79af4:
        unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 0, 0);
        unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
        unitResultNode->u.tail.f174 = currentTargetTile[0];
        unitResultNode->u.tail.f175 = currentTargetTile[1];
        SaveData_SetFlag((u16)Dir_GetConfiguredPositionGroupFlagId(Dir_FindConfiguredPositionGroup(currentTargetTile)), 1);
        k3++;
        currentTargetTile = currentTargetTile + 2;
    c79b6c:
        if (k3 < nn) goto b79af4;
    }
    if (selfEffectsProcessed == 0) {
        selfEffectResultNode = Battle_ResolveSelfAbilityEffects(effectResultBuffer, resultListOwner, g, actionDescriptor, actionResultNode, sourceTileX, sourceTileY, sourceTileX, sourceTileY, p7, 0, p8);
    }
    if (Ability_HasEffectOperation0F(abilityId) != 0) {
        currentTargetTile = targetTiles;
        targetTileIndex = 0;
        goto c79d34;
    b79c00:
        if (Unit_FindAtTile(currentTargetTile[0], currentTargetTile[1]) == 0) {
            s32 hv;
            u8 dirv;
            if (Battle_HasUnitPlacementCapacity(-1) == 0) goto l79d44;
            dirv = Battle_GetDirectionToFilteredUnitCentroid(flg(initiatingUnit, 1) == 0, currentTargetTile[0], currentTargetTile[1]);
            hv = EventScript_ResolvePlacementTemplateIndex(0x7f);
            if (hv != 0xff) {
                hv = Unit_FindOrCreateFromEventTemplate((u8)hv, 0x80, currentTargetTile[0], currentTargetTile[1], dirv);
                Battle_SetUnitReadinessToOneHundred(hv);
                MenuGraphics_AppendUnitResourceLoad(hv);
                UnitActor_SetVisibleByUnit(hv, 1);
                UnitActor_SetAlphaByUnit(hv, 0);
                unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 0, 0);
                unitResultNode->unit = hv;
                unitResultNode->facingDirection = dirv;
                unitResultNode->u.el[0].f4 |= 0x8000;
                unitResultNode->u.el[0].fa = 0x1e;
                unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
            }
        }
        targetTileIndex = targetTileIndex + 1;
        currentTargetTile = currentTargetTile + 2;
    c79d34:
        if (targetTileIndex < targetTileCount) goto b79c00;
    }
l79d44:
    if (p7 == 0) {
        if ((Ability_HasEffectType2A(abilityId) != 0 && !flg(actionResultNode->actingUnit, 1)) || actionDescriptor->f4 != 0) {
            if (actionDescriptor->f4 != 0) {
                placementUnits[0] = actionDescriptor->f4;
                placementUnitCount = 1;
            } else {
                placementUnitCount = UnitList_CollectUnitsWithUnsetTilePosition(placementUnits, 0xc);
                if (Ability_UsesUnitCenteredPlacementTiles(abilityId) != 0) {
                    Mem_Free(targetTiles);
                    Map_GetTileDimensions(&q.q135, &q.q134);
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
            if (abilityRecord->b1 == 0 && p9 == 0 && actionResultNode->actingUnit == placementUnits[k3]) goto n7a164;
            {
                u32 own;
                unsigned long tgt;
                u8 y8 = ((volatile u8 *)currentTargetTile)[1];
                u8 x8 = ((volatile u8 *)currentTargetTile)[0];
                tgt = placementUnits[k3];
                own = actionResultNode->actingUnit;
                MI_CpuFill8(&placementCalculationInputs, 0, 0x1c);
                placementCalculationInputs.sourceUnit = own;
                placementCalculationInputs.targetTileX = x8;
                placementCalculationInputs.targetUnit = tgt;
                placementCalculationInputs.targetTileY = y8;
                placementCalculationInputs.battleContext = (u32)g;
                placementCalculationInputs.abilityId = abilityId;
                placementCalculationInputs.sourceTileX = sourceTileX;
                placementCalculationInputs.sourceTileY = sourceTileY;
                placementCalculationInputs.effectValueScaleFx12 = effectValueScaleFx12;
                placementCalculationInputs.f0 = p7;
                placementCalculationInputs.f1 = p8 != 0;
                placementCalculationInputs.f2 = 0;
                placementCalculationInputs.f3 = 0;
                placementCalculationInputs.f4 = 0;
                placementCalculationInputs.h1 = abilityId;
                cnt = Battle_CalculateAbilityEffectResults(placementEffectResults, &placementCalculationInputs);
                if (cnt == 0) goto n7a13c;
                if (BattleResult_HasUnitPlacementRequest(placementEffectResults, cnt) == 0) goto n7a13c;
                unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 0, 0);
                unitResultNode->unit = placementUnits[k3];
                unitResultNode->u.el[0].f6 = Unit_GetNthWeapon(actionResultNode->actingUnit, 0);
                placementUnitSlot[8] = currentTargetTile[0];
                placementUnitSlot[9] = currentTargetTile[1];
                Unit_SetBattleDirectionIfAllowed(placementUnits[k3], Rand_NextU32(0) & 3);
                unitResultNode->facingDirection = placementUnitSlot[0xa];
                unitResultNode->stateAnimationId = 0xfffe;
                resultAnimationId = Unit_GetAbilityResultAnimationId(placementUnits[k3], (u16)actionResultNode->actionDescriptor.fc);
                if (actionDescriptor->f4 == 0) resultAnimationId = 0x1e;
                tgt = placementUnits[k3];
                emptyResultAnimationId = Unit_GetAbilityEmptyResultAnimationId(tgt, abilityId);
                BattleResult_BuildUnitPresentation(g, unitResultNode->u.el, placementEffectResults, cnt, resultAnimationId, emptyResultAnimationId, 0, 0, 0, tgt, 0, 0, 0, p8, 1);
                unitResultNode->presentationCount = unitResultNode->presentationCount + 1;
                UnitActor_SetAlpha(UnitActor_GetOrCreateDefault(g + 0x9db8, placementUnits[k3]), 0);
                goto d7a11c;
            d7a10c:
                (*(void (**)(u32))(*(u32 *)(g + 0xc90c) + 0xc))(1);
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
    if (Ability_UsesContiguousTargetDisplacement((u16)actionDescriptor->fc) != 0) actionResultNode->f35 = 0xd;
    actionResultNode->actorStateAnimationId = Unit_GetStateAnimationId(actionResultNode->actingUnit);
    if (selfEffectResultNode != 0) {
        O8 *po = (O8 *)p8;
        po->f0c = List_Append(po->f0c, selfEffectResultNode);
    }
    if (Battle_CountActionUnitEntries(actionResultNode) == 0) {
        s9c |= 2;
        *(u16 *)((u8 *)actionResultNode->actingUnit + 0x38) = resourceValueBeforeCost;
    }
    Battle_RestoreTemporaryUnitPositions(positionOverrideWorkspace);
    Battle_MoveDisplacementMarksToFinalUnitResults(actionResultNode);
    Mem_Free(targetTiles);
    Battle_ProcessQueuedUnitTileInteractions(resultListOwner, g, p8, p7);
    return s9c;
}
