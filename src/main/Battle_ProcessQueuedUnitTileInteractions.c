#include "types.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off

typedef struct QueuedInteractionUnitPrefixView { u8 pad[0x10]; u32 unit; } QueuedInteractionUnitPrefixView;
typedef struct { u8 pad[0x14]; QueuedInteractionUnitPrefixView *pendingTileInteractionList; } QueuedInteractionWorkContextPrefixView;
typedef struct { u8 pad[0x12]; u8 interactionProcessed; } QueuedInteractionMapEntryPrefixView;
typedef struct { u8 pad[0x35]; u8 actionPresentationMode; } QueuedInteractionActionResultPrefixView;
typedef struct {
    u8 pad[0x10];
    u32 unit;
    u8 pad14[4];
    u16 auxPlaybackSelector;
    u8 presentationCount : 4;
    u8 hi1a : 4;
    u8 facingDirection : 4;
    u8 hi1b : 4;
} QueuedInteractionUnitResultPrefixView;
typedef struct {
    s32 outcomeFlags;
    u32 pad70;
    s32 effectValue;
    u32 pad78;
    u8 unitFlagRemovalBits[12];
    u8 unitFlagAdditionBits[12];
    u32 pad94;
} QueuedTileInteractionEffectResultView;

extern s32 Unit_GetFootprintTiles(void *tileCoordinatesOut, u32 unit, u32 anchorTileX, u32 anchorTileY);
extern QueuedInteractionMapEntryPrefixView *BattleMapObject_FindFirstEntryAtTile(void *mapObjectContext, u8 tileX, u8 tileY);
extern QueuedInteractionMapEntryPrefixView *BattleMapObject_FindNextEntryAtTile(QueuedInteractionMapEntryPrefixView *mapObjectEntry, u8 tileX, u8 tileY);
extern u32 *BattleMapObject_GetTileData(QueuedInteractionMapEntryPrefixView *mapObjectEntry);
extern QueuedInteractionActionResultPrefixView *Battle_AppendActionResultNode(u32 resultListOwner);
extern QueuedInteractionUnitResultPrefixView *Battle_AppendUnitResultNode(QueuedInteractionActionResultPrefixView *actionResultNode, u32 appendToSelfEffectList, u32 appendToReactionList);
extern s32 Unit_TestStateFlagOne(u32 unit);
extern s32 Unit_TestFlagSafe(u32 unit, u32 flagIndex);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern u32 Unit_IsFlagFiveSet(u32 unit);
extern u32 Unit_CanTriggerEquipmentRecovery(u32 unit);
extern s32 BattleCalc_CallFunction(void *calculationContext, s32 programClassIndex, s32 functionIndex, const void *argumentFormat, ...);
extern u32 Unit_GetAbilityResultAnimationId(u32 unit, u32 abilityId);
extern u32 Unit_GetAbilityEmptyResultAnimationId(u32 unit, u32 abilityId);
extern void BattleResult_BuildUnitPresentation(u8 *battleContext, void *presentationOut, void *effectResults, s32 effectResultCount, u32 resultAnimationId, u32 emptyResultAnimationId, u32 selfEffectPass, u32 secondaryPresentationPhase, u32 sourceUnit, u32 presentationUnit, u32 weaponItemId, u32 abilityId, u32 commandId, void *stateChangeAndFollowupContext, u32 fallbackHookEnabled);
extern void Battle_AppendUnitStateChangeRecord(u32 unit, u32 b, u32 fadeOutRequested, u32 sameUnitSelfEffectRequested, u32 e, u32 f, u32 dropQueryOverrideRequested, void *stateChangeAndFollowupContext);
extern QueuedInteractionUnitPrefixView *List_Remove(void *list, void *node);
extern const u8 gBattleTileInteractionValueQueryArgumentFormat[];
extern const u8 gBattleTileInteractionApplyOperationArgumentFormat[];

void Battle_ProcessQueuedUnitTileInteractions(u32 resultListOwner, u8 *battleContext, QueuedInteractionWorkContextPrefixView *stateChangeAndFollowupContext)
{
    QueuedInteractionUnitPrefixView *queuedInteraction;
    QueuedInteractionMapEntryPrefixView *mapObjectEntry;
    u32 r7;
    QueuedInteractionUnitResultPrefixView *unitResultNode;
    s32 r9;
    QueuedTileInteractionEffectResultView interactionEffectResult;
    u8 footprintTiles[0x14];
    u32 resultAnimationId;
    s32 v48;
    u8 footprintTileX;
    u8 footprintTileY;
    s32 footprintTileCount;
    s32 footprintTileIndex;
    s32 t1;
    u32 equipmentRecoveryEligible;

    queuedInteraction = stateChangeAndFollowupContext->pendingTileInteractionList;
    if (queuedInteraction == 0) return;
    goto cond0;
body0:
    footprintTileCount = Unit_GetFootprintTiles(footprintTiles, queuedInteraction->unit, 0xff, 0xff);
    footprintTileIndex = 0;
    goto cond1;
body1:
    footprintTileX = ((u8 (*)[2])footprintTiles)[footprintTileIndex][0];
    footprintTileY = ((u8 (*)[2])(footprintTiles + 1))[footprintTileIndex][0];
    mapObjectEntry = BattleMapObject_FindFirstEntryAtTile(battleContext + 0x328 + 0xc400, footprintTileX, footprintTileY);
    goto cond2;
body2:
    if (mapObjectEntry->interactionProcessed == 0) {
        mapObjectEntry->interactionProcessed = 1;
        r7 = (u32)Battle_AppendActionResultNode(resultListOwner);
        ((QueuedInteractionActionResultPrefixView *)r7)->actionPresentationMode = 0xc;
        r9 = Unit_TestStateFlagOne(queuedInteraction->unit);
        v48 = Unit_TestFlagSafe(queuedInteraction->unit, 2);
        MI_CpuFill8(&interactionEffectResult, 0, 0x2c);
        MI_CpuFill8(battleContext + 0x4c0 + 0xc000, 0, 0xc);
        MI_CpuFill8(battleContext + 0xb4 + 0xc400, 0, 0xc);
        unitResultNode = Battle_AppendUnitResultNode((QueuedInteractionActionResultPrefixView *)r7, 0, 0);
        unitResultNode->unit = queuedInteraction->unit;
        unitResultNode->facingDirection = (u8)Unit_GetBattleSlotProperty(queuedInteraction->unit, 0x30);
        unitResultNode->auxPlaybackSelector = (u8)((*BattleMapObject_GetTileData(mapObjectEntry) << 20) >> 28);
        r7 = Unit_IsFlagFiveSet(queuedInteraction->unit);
        equipmentRecoveryEligible = Unit_CanTriggerEquipmentRecovery(queuedInteraction->unit);
        if (r7 != 0) equipmentRecoveryEligible = 0;
        interactionEffectResult.effectValue = BattleCalc_CallFunction(battleContext + 0x6c + 0xc400, 4, 0x4001, gBattleTileInteractionValueQueryArgumentFormat, queuedInteraction->unit, BattleMapObject_GetTileData(mapObjectEntry), 0);
        interactionEffectResult.outcomeFlags = BattleCalc_CallFunction(battleContext + 0x6c + 0xc400, 0, 0x4001, gBattleTileInteractionApplyOperationArgumentFormat, queuedInteraction->unit, BattleMapObject_GetTileData(mapObjectEntry), interactionEffectResult.effectValue, 0);
        MI_CpuCopy8(battleContext + 0x4c0 + 0xc000, interactionEffectResult.unitFlagAdditionBits, 0xc);
        MI_CpuCopy8(battleContext + 0xb4 + 0xc400, interactionEffectResult.unitFlagRemovalBits, 0xc);
        resultAnimationId = Unit_GetAbilityResultAnimationId(queuedInteraction->unit, 0x31f);
        BattleResult_BuildUnitPresentation(battleContext, (u8 *)unitResultNode + 0x60, &interactionEffectResult, 1, resultAnimationId, Unit_GetAbilityEmptyResultAnimationId(queuedInteraction->unit, 0x31f), 0, 0, 0, queuedInteraction->unit, 0, 0, 0, stateChangeAndFollowupContext, 0);
        unitResultNode->presentationCount++;
        if (r9 == 0 && Unit_TestStateFlagOne(queuedInteraction->unit) != 0) {
            r9 = 1;
        } else {
            r9 = 0;
        }
        if (v48 == 0 && Unit_TestFlagSafe(queuedInteraction->unit, 2) != 0) {
            t1 = 1;
        } else {
            t1 = 0;
        }
        if (r9 != 0 || t1 != 0) {
            Battle_AppendUnitStateChangeRecord(queuedInteraction->unit, t1, 0, r7, equipmentRecoveryEligible, 0, 0, stateChangeAndFollowupContext);
        }
    }
    mapObjectEntry = BattleMapObject_FindNextEntryAtTile(mapObjectEntry, footprintTileX, footprintTileY);
cond2:
    if (mapObjectEntry != 0) goto body2;
    footprintTileIndex++;
cond1:
    if (footprintTileIndex < footprintTileCount) goto body1;
    queuedInteraction = stateChangeAndFollowupContext->pendingTileInteractionList = List_Remove(stateChangeAndFollowupContext->pendingTileInteractionList, queuedInteraction);
cond0:
    if (queuedInteraction != 0) goto body0;
}
