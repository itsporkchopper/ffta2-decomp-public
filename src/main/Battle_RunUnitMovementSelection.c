#include "task.h"
#include "unit_actor_movement.h"
#include "pad.h"
#include "unit_actor.h"
#include "battle_context.h"

#pragma opt_common_subs off

typedef struct BattleMovementWaitContextView {
    u8 p0[0xc];
    void (*waitCallback)(s32 a);
} BattleMovementWaitContextView;

typedef struct BattleTileSearchRequestPrefixView {
    u8 p0[0x14];
    u8 movementMode;
} BattleTileSearchRequestPrefixView;

extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern void MapCursor_SetTilePosition(s32 tileX, s32 tileY);
extern void MapCursor_SetMode(s32 mode);
extern UnitActor *UnitActor_FindByUnit(s32 actorManager, s32 unit);
extern s32 Battle_IsTileSearchRequestQueued(BattleTileSearchRequestPrefixView *request);
extern s32 Battle_GetUnitTileHighlightCode(s32 unit);
extern void Battle_HighlightTileSearchResults(BattleTileSearchRequestPrefixView *tileSearchRequest, s32 highlightCode, s32 costLimit);
extern void Battle_MoveCameraToUnitAndWait(s32 actorManager, s32 unit, s32 unused, BattleMovementWaitContextView *waitContext);
extern s32 Battle_UsesAutomaticUnitCommandInput(s32 unit);
extern BattleContext *Battle_GetContext(void);
extern void Sound_PlayMenuEffect(s32 effectId);
extern void Battle_SetUnitWindowSelectionFromUnit(s32 unit, s32 requestUnitSelection);
extern void Unit_GetTilePosition(s32 unit, u8 *x, u8 *y);
extern void Map_CalculateTilePairViewOffset(s16 *viewOffsetOut, s32 sourceTileX, s32 sourceTileY, s32 destinationTileX, s32 destinationTileY);
extern void Battle_StartFourPointCameraMove(s32 destinationViewX, s32 destinationViewY, s32 stepCount);
extern s32 Battle_GetCameraMoveState(void);
extern void Battle_RemoveFirstActionCommand(BattleContext *battleContext);
extern void UiTextPanel_Show(s32 groupSelector, s32 panelId, s32 messageId, s32 verticalSlotIndex);
extern void Battle_SetUnitSelectionEnabled(s32 enabled);

extern s32 Battle_ApplyTouchConfirmCancel(s32 pressedKeys);
extern void UiTextPanel_HideGroup(s32 groupSelector);
extern void Map_GetCursorTile(u8 *x, u8 *y);
extern s32 Battle_IsTileSearchDestinationAllowed(BattleTileSearchRequestPrefixView *tileSearchRequest, s32 x, s32 y, s32 costLimit);
extern void Map_ClearAllTileHighlightCodes(void);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void Map_SetTileHighlightCode(s32 tileX, s32 tileY, s32 highlightCode);
extern void Map_SetTileHighlightDrawingEnabled(s32 enabled);
extern void Battle_RequestFirstCachedOrderUnitPreview();
extern s32 abs(s32 x);
extern void UnitActor_AnnotateMovementPath(UnitActor *actor, u8 *movementCommands, s32 currentTileX, s32 currentTileY, s32 useUnitDataMovementMode);
extern void UnitActor_RunMovementWithCameraTracking(s32 actorManager, UnitActor *actor, u8 *movementCommands, s32 movementStepIncrement, BattleMovementWaitContextView *waitContext);
extern void UnitActor_QueueStateAnimation(s32 manager, UnitActor *actor, s32 pauseAtFirstFrame);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_SyncTilePlacementFromWorldPosition(UnitActor *actor);

s32 Battle_RunUnitMovementSelection(s32 actorManager, s32 movingUnit, s32 c, s32 d, s32 p5, s32 p6, s32 p7, BattleMovementWaitContextView *waitContext)
{
    s32 initialSlotTileX;
    s32 initialSlotTileY;
    struct {
        u8 sourceTileY, sourceTileX, destinationTileY, destinationTileX;
        s16 cameraViewOffset[3];
        /* The byte view retains the native stack protector. */
        union {
            u8 movementCommandBytes[0x80];
            UnitActorMovementCommand movementCommands[32];
        };
    } movementWork;
    s32 movementSelected;
    s32 destinationCostLimit;
    u8 *py;
    s32 r4;
    s32 unitMovementCostLimit;
    u8 *px;
    UnitActor *unitActor;
    BattleActionCommand *queuedAction;
    BattleContext *battleContext;

    initialSlotTileX = (u8)Unit_GetBattleSlotProperty(movingUnit, 0x2e);
    initialSlotTileY = (u8)Unit_GetBattleSlotProperty(movingUnit, 0x2f);
    MapCursor_SetTilePosition(initialSlotTileX, initialSlotTileY);
    MapCursor_SetMode(4);
    unitActor = UnitActor_FindByUnit(actorManager, movingUnit);
w1:
    if (Battle_IsTileSearchRequestQueued(unitActor->tileSearchRequest) != 0) {
        waitContext->waitCallback(1);
        goto w1;
    }
    unitMovementCostLimit = Unit_GetBattleSlotProperty(movingUnit, 0x34);
    Battle_HighlightTileSearchResults(unitActor->tileSearchRequest, (u8)Battle_GetUnitTileHighlightCode(movingUnit), (u16)unitMovementCostLimit);
    Battle_MoveCameraToUnitAndWait(actorManager, movingUnit, p5, waitContext);
    if (Battle_UsesAutomaticUnitCommandInput(movingUnit) != 0) {
        queuedAction = Battle_GetContext()->actionCommandQueue;
        Task_WaitForInputOrTimeout((TaskRecord *)waitContext, 8, 1, 0xa9, 0);
        movementWork.destinationTileX = queuedAction->targetTileX;
        movementWork.destinationTileY = queuedAction->targetTileY;
        movementSelected = 1;
        MapCursor_SetTilePosition(movementWork.destinationTileX, movementWork.destinationTileY);
        Sound_PlayMenuEffect(6);
        Battle_SetUnitWindowSelectionFromUnit(0, 0);
        Unit_GetTilePosition(movingUnit, &movementWork.sourceTileX, &movementWork.sourceTileY);
        Map_CalculateTilePairViewOffset(movementWork.cameraViewOffset, movementWork.sourceTileX, movementWork.sourceTileY, movementWork.destinationTileX, movementWork.destinationTileY);
        Battle_StartFourPointCameraMove(movementWork.cameraViewOffset[0], movementWork.cameraViewOffset[1], 0x14);
        r4 = movementSelected;
        goto c2;
w2:
        waitContext->waitCallback(r4);
c2:
        if (Battle_GetCameraMoveState() != 0) goto w2;
        Task_WaitForInputOrTimeout((TaskRecord *)waitContext, 8, 1, 0xa9, 0);
        Battle_RemoveFirstActionCommand(
            Battle_GetContext());
        Sound_PlayMenuEffect(1);
        MapCursor_SetMode(0);
    } else {
        UiTextPanel_Show(0, 3, 0x23de, 0);
        MapCursor_SetMode(1);
        Battle_SetUnitSelectionEnabled(1);
        waitContext->waitCallback(1);
        destinationCostLimit = unitMovementCostLimit;
        destinationCostLimit &= 0xffff;
        for (;;) {
            r4 = Battle_ApplyTouchConfirmCancel(Pad_GetPressed());
            if (r4 & 2) {
                movementSelected = 0;
                Sound_PlayMenuEffect(4);
                UiTextPanel_HideGroup(0);
                break;
            }
            if (r4 & 1) {
                Map_GetCursorTile(&movementWork.destinationTileX, &movementWork.destinationTileY);
                if (Battle_IsTileSearchDestinationAllowed(unitActor->tileSearchRequest, movementWork.destinationTileX, movementWork.destinationTileY, destinationCostLimit) != 0) {
                    movementSelected = 1;
                    Sound_PlayMenuEffect(1);
                    UiTextPanel_HideGroup(0);
                    break;
                }
                Sound_PlayMenuEffect(10);
            }
            waitContext->waitCallback(1);
        }
        Battle_SetUnitSelectionEnabled(0);
    }
    if (movementSelected != 0) {
        if ((u8)Unit_GetBattleSlotProperty(movingUnit, 0x2e) == movementWork.destinationTileX && (u8)Unit_GetBattleSlotProperty(movingUnit, 0x2f) == movementWork.destinationTileY) {
            movementSelected = 0;
        } else {
            MI_CpuFill8(&movementWork.movementCommands, 0, sizeof(movementWork.movementCommands));
            Map_ClearAllTileHighlightCodes();
            Map_SetTileHighlightCode(movementWork.destinationTileX, movementWork.destinationTileY, (u8)Battle_GetUnitTileHighlightCode(movingUnit));
            Map_SetTileHighlightDrawingEnabled(1);
            MapCursor_SetMode(0);
            Battle_SetUnitWindowSelectionFromUnit(0, 1);
            Battle_RequestFirstCachedOrderUnitPreview();
            Battle_MoveCameraToUnitAndWait(actorManager, movingUnit, p5, waitContext);
            battleContext = Battle_GetContext();
            battleContext->tilesMovedThisTurn = Battle_BuildTileSearchPath(unitActor->tileSearchRequest, movementWork.movementCommands, movementWork.destinationTileX, movementWork.destinationTileY) - 1;
            if (unitActor->tileSearchRequest == 0 || (unitActor->tileSearchRequest != 0 && ((BattleTileSearchRequestPrefixView *)unitActor->tileSearchRequest)->movementMode == 3)) {
                battleContext = Battle_GetContext();
                r4 = abs(initialSlotTileX - movementWork.destinationTileX);
                battleContext->tilesMovedThisTurn = r4 + abs(initialSlotTileY - movementWork.destinationTileY);
            }
            r4 = Unit_GetBattleSlotProperty(movingUnit, 0x2e);
            UnitActor_AnnotateMovementPath(unitActor, (u8 *)&movementWork.movementCommands, (u8)r4, (u8)Unit_GetBattleSlotProperty(movingUnit, 0x2f), 0);
            UnitActor_RunMovementWithCameraTracking(actorManager, unitActor, (u8 *)&movementWork.movementCommands, 2, waitContext);
            UnitActor_QueueStateAnimation(actorManager, unitActor, 0);
w3:
            if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, movingUnit) == 0) {
                waitContext->waitCallback(1);
                goto w3;
            }
            Battle_RequestFirstCachedOrderUnitPreview(waitContext);
        }
    }
    Map_ClearAllTileHighlightCodes();
    if (Battle_UsesAutomaticUnitCommandInput(movingUnit) != 0) UnitActor_SyncTilePlacementFromWorldPosition(unitActor);
    return movementSelected;
}
