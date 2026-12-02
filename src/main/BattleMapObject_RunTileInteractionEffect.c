#include "battle_context.h"
#include "save_data.h"
typedef struct { u32 f0, f4, f8; void (*yieldCallback)(u32); } TileInteractionYieldContextPrefixView;
typedef struct { u32 unit, mapObjectEntry; } TileInteractionRecordPrefixView;
typedef struct {
    u8 primaryBattleSlot; u8 pad[3]; u8 *initialData; u32 initialDataByteCount; u32 effectHandle; void *attachmentSignalCallback; TileInteractionRecordPrefixView *attachmentSignalArgument; void *primarySignalCallback; TileInteractionRecordPrefixView *primarySignalArgument;
    u8 cameraFocusTileX; u8 cameraFocusTileY; u8 pad2[2]; u8 directionFlags[12];
} TileInteractionEffectInstanceRequest;
extern s32 Unit_GetProperty(u32, s32);
extern SaveMapObjectTileData *BattleMapObject_GetTileData(u32);
extern u32 BattleMapObject_NormalizeAuxPlaybackSelector(u32 selector);
extern u32 EfxAux_GetIndexedMagicResourceId(s32 index);
extern u32 Efx_RequestMagicResource(u32, u32);
extern void Efx_WaitForHandleReadyOrAbsent(u32, TileInteractionYieldContextPrefixView *);
extern void MI_CpuFill8(void *, u32, u32);
extern void BattleMapObject_ApplyTileInteractionUnitEffects(void);
extern u32 Unit_GetDirection(u32);
extern void EfxPool_ApplyDirectionFlags(void *, u32);
extern void EfxPool_CreateInstance(void *);
extern s32 Efx_IsHandleFinishedOrAbsent(u32);
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_AreAllQueuesEmpty(void *);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, u32);
extern s32 BattleVisual_IsActiveDisplayListEmptyOrAbsent(void);
void BattleMapObject_RunTileInteractionEffect(TileInteractionRecordPrefixView *interactionRecord, u32 cameraFocusTileX, u32 cameraFocusTileY, TileInteractionYieldContextPrefixView *yieldContext)
{
    u8 unitSlot;
    TileInteractionEffectInstanceRequest instanceRequest;
    u32 effectHandle, playbackSelector;
    s32 allActorQueuesEmpty;
    unitSlot = Unit_GetProperty(interactionRecord->unit, 2);
    playbackSelector = BattleMapObject_NormalizeAuxPlaybackSelector((u8)BattleMapObject_GetTileData(interactionRecord->mapObjectEntry)->auxPlaybackSelector);
    effectHandle = Efx_RequestMagicResource(EfxAux_GetIndexedMagicResourceId((s32)playbackSelector), 1);
    Efx_WaitForHandleReadyOrAbsent(effectHandle, yieldContext);
    MI_CpuFill8(&instanceRequest, 0, 0x30);
    instanceRequest.primaryBattleSlot = unitSlot;
    instanceRequest.initialData = &unitSlot;
    instanceRequest.initialDataByteCount = 1;
    instanceRequest.cameraFocusTileX = cameraFocusTileX;
    instanceRequest.attachmentSignalCallback = (void *)BattleMapObject_ApplyTileInteractionUnitEffects;
    instanceRequest.effectHandle = effectHandle;
    instanceRequest.attachmentSignalArgument = interactionRecord;
    instanceRequest.cameraFocusTileY = cameraFocusTileY;
    instanceRequest.primarySignalCallback = (void *)BattleMapObject_ApplyTileInteractionUnitEffects;
    instanceRequest.primarySignalArgument = interactionRecord;
    EfxPool_ApplyDirectionFlags(instanceRequest.directionFlags, Unit_GetDirection(interactionRecord->unit));
    EfxPool_CreateInstance(&instanceRequest);
loop:
    yieldContext->yieldCallback(1);
    if (Efx_IsHandleFinishedOrAbsent(effectHandle) == 0) goto loop;
    if (Battle_GetContext() == 0) allActorQueuesEmpty = 1;
    else allActorQueuesEmpty = UnitActor_AreAllQueuesEmpty(&Battle_GetContext()->actorManager);
    if (allActorQueuesEmpty == 0) goto loop;
loop2:
    yieldContext->yieldCallback(1);
    if (UnitActor_IsQueueEmptyByUnit(&Battle_GetContext()->actorManager, interactionRecord->unit) == 0) goto loop2;
    if (BattleVisual_IsActiveDisplayListEmptyOrAbsent() == 0) goto loop2;
}
