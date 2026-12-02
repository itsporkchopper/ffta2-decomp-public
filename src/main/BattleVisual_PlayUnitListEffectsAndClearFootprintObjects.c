#include "battle_context.h"
#include "save_data.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } BattleUnitListEffectTaskYieldPrefixView;
#include "battle_action.h"
typedef struct {
    u8 primaryBattleSlot; u8 pad[3]; u8 *initialData; s32 initialDataSizeBytes; void *effectHandle; void *attachmentSignalCallbackAddress; BattleUnitResult *attachmentSignalArgument; void *primarySignalCallbackAddress; BattleUnitResult *primarySignalArgument; u8 cameraFocusTileX; u8 cameraFocusTileY; u8 pad2[2]; u8 directionFlags[12];
} BattleUnitListEffectInstanceRequestView;
typedef struct { u8 tileY; u8 tileX; u8 primaryBattleSlot; u8 footprintTileCoordinates[0x15]; BattleUnitListEffectInstanceRequestView instanceRequest; } BattleUnitListEffectWorkspace;
struct MessagePromptYieldContextView;
extern u32 Obj_RunDismissibleMessagePrompt(u32 messageId, s32 menuCueSelector, struct MessagePromptYieldContextView *yieldContext);
extern BattleUnitResult *Battle_GetPrimaryActionUnitList(BattleActionResult *);
extern BattleUnitResult *Battle_GetNextActionUnitEntry(BattleActionResult *, BattleUnitResult *);
extern s32 Unit_GetProperty(u32, s32);
extern void Unit_GetTilePosition(u32, void *, void *);
extern u32 BattleMapObject_NormalizeAuxPlaybackSelectorThunk(u32 selector);
extern u32 EfxAux_GetIndexedMagicResourceId(s32 index);
extern s32 Efx_RequestMagicResource(s32, s32);
extern void Efx_WaitForHandleReadyOrAbsent(s32, void *);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Unit_GetDirection(u32);
extern void EfxPool_ApplyDirectionFlags(void *, s32);
extern void EfxPool_CreateInstance(void *);
extern s32 Efx_IsHandleFinishedOrAbsent(s32);
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_AreAllQueuesEmpty(s32);
extern s32 UnitActor_IsQueueEmptyByUnit(s32, u32);
extern s32 BattleVisual_IsActiveDisplayListEmptyOrAbsent(void);
extern s32 Unit_GetFootprintTiles(void *, u32, s32, s32);
extern s32 BattleMapObject_FindFirstEntryAtTile(void *, s32, s32);
extern SaveMapObjectTileData *BattleMapObject_UnlinkEntry(void *, s32);
extern void BattleMapObject_TryClearTileData(SaveMapObjectTileData *);
extern void BattleVisual_ApplyUnitVisualStateSequence(void);
void BattleVisual_PlayUnitListEffectsAndClearFootprintObjects(BattleContext *battleContext, BattleActionResult *actionResultNode, BattleUnitListEffectTaskYieldPrefixView *taskContext)
{
    BattleUnitListEffectWorkspace effectWorkspace;
    s32 allActorQueuesEmptyOrContextAbsent;
    s32 z;
    u8 *footprintTileYBytes;
    u8 *footprintTileXBytes;
    BattleUnitResult *unitEntry;
    s32 footprintTileCount;
    s32 footprintTileIndex;
    s32 effectHandle;
    u32 playbackSelector;
    s32 mapObjectEntryAddress;
    z = 0;
    Obj_RunDismissibleMessagePrompt(0x90e3, -1, (struct MessagePromptYieldContextView *)taskContext);
    unitEntry = Battle_GetPrimaryActionUnitList(actionResultNode);
    goto c0;
b0:
    effectWorkspace.primaryBattleSlot = Unit_GetProperty(unitEntry->unit, 2);
    Unit_GetTilePosition(unitEntry->unit, &effectWorkspace.tileX, &effectWorkspace.tileY);
    playbackSelector = BattleMapObject_NormalizeAuxPlaybackSelectorThunk((u8)unitEntry->stateAnimationId);
    effectHandle = Efx_RequestMagicResource(EfxAux_GetIndexedMagicResourceId((s32)playbackSelector), 1);
    Efx_WaitForHandleReadyOrAbsent(effectHandle, taskContext);
    MI_CpuFill8(&effectWorkspace.instanceRequest, 0, 0x30);
    effectWorkspace.instanceRequest.initialDataSizeBytes = 1;
    effectWorkspace.instanceRequest.primaryBattleSlot = effectWorkspace.primaryBattleSlot;
    effectWorkspace.instanceRequest.initialData = &effectWorkspace.primaryBattleSlot;
    effectWorkspace.instanceRequest.effectHandle = (void *)effectHandle;
    effectWorkspace.instanceRequest.attachmentSignalArgument = unitEntry;
    effectWorkspace.instanceRequest.cameraFocusTileX = effectWorkspace.tileX;
    effectWorkspace.instanceRequest.primarySignalArgument = unitEntry;
    effectWorkspace.instanceRequest.attachmentSignalCallbackAddress = (void *)BattleVisual_ApplyUnitVisualStateSequence;
    effectWorkspace.instanceRequest.cameraFocusTileY = effectWorkspace.tileY;
    effectWorkspace.instanceRequest.primarySignalCallbackAddress = (void *)BattleVisual_ApplyUnitVisualStateSequence;
    EfxPool_ApplyDirectionFlags(effectWorkspace.instanceRequest.directionFlags, Unit_GetDirection(unitEntry->unit));
    EfxPool_CreateInstance(&effectWorkspace.instanceRequest);
l1:
    taskContext->yieldCallback(1);
    if (Efx_IsHandleFinishedOrAbsent(effectHandle) == 0) goto l1;
    if (Battle_GetContext() == 0) {
        allActorQueuesEmptyOrContextAbsent = 1;
    } else {
        allActorQueuesEmptyOrContextAbsent = UnitActor_AreAllQueuesEmpty((s32)&Battle_GetContext()->actorManager);
    }
    if (allActorQueuesEmptyOrContextAbsent == 0) goto l1;
l2:
    taskContext->yieldCallback(1);
    if (UnitActor_IsQueueEmptyByUnit((s32)&Battle_GetContext()->actorManager, unitEntry->unit) == 0) goto l2;
    if (BattleVisual_IsActiveDisplayListEmptyOrAbsent() == 0) goto l2;
    unitEntry = Battle_GetNextActionUnitEntry(actionResultNode, unitEntry);
c0:
    if (unitEntry != 0) goto b0;
    unitEntry = Battle_GetPrimaryActionUnitList(actionResultNode);
    goto c1;
b1:
    footprintTileCount = Unit_GetFootprintTiles(effectWorkspace.footprintTileCoordinates, unitEntry->unit, 0xff, 0xff);
    footprintTileXBytes = effectWorkspace.footprintTileCoordinates; footprintTileYBytes = effectWorkspace.footprintTileCoordinates + 1;
    footprintTileIndex = z;
    goto c2;
b2:
    mapObjectEntryAddress = BattleMapObject_FindFirstEntryAtTile(battleContext->mapObjectManager, footprintTileXBytes[footprintTileIndex * 2], footprintTileYBytes[footprintTileIndex * 2]);
    goto c3;
b3:
    BattleMapObject_TryClearTileData(BattleMapObject_UnlinkEntry(battleContext->mapObjectManager, mapObjectEntryAddress));
    mapObjectEntryAddress = BattleMapObject_FindFirstEntryAtTile(battleContext->mapObjectManager, footprintTileXBytes[footprintTileIndex * 2], footprintTileYBytes[footprintTileIndex * 2]);
c3:
    if (mapObjectEntryAddress != 0) goto b3;
    footprintTileIndex++;
c2:
    if (footprintTileIndex < footprintTileCount) goto b2;
    unitEntry = Battle_GetNextActionUnitEntry(actionResultNode, unitEntry);
c1:
    if (unitEntry != 0) goto b1;
}
