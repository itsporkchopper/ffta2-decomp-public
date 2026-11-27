#include "types.h"
typedef struct { u32 f0 : 1; } Fl;
typedef struct { u8 pad[0xc]; void (*yield)(u32); } DirectionSelectionTaskYieldView;
typedef struct { u8 pad[0x10]; u8 *spriteAnimation; } DirectionSelectionAnimationEntryView;
typedef struct { u8 pad[0x3c]; u16 projectedX; u16 projectedY; u16 projectedDepth; u8 pad2[0x32]; DirectionSelectionAnimationEntryView *animationEntry; } DirectionSelectionActorView;
typedef struct { u8 pad[4]; s16 screenX; s16 screenY; s16 projectedDepth; u8 selectedDirection; u8 pad2[5]; } UnitDirectionCursorStateView;
extern void MI_CpuFill8(void *, u32, u32);
extern u8 *Battle_GetContext(void);
extern u8 UnitActor_GetDirection(DirectionSelectionActorView *);
extern u32 MapCursor_GetMode(void);
extern void MapCursor_SetMode(u32);
extern u32 UnitActor_GetUnit(DirectionSelectionActorView *);
extern void Battle_SetUnitWindowSelectionFromUnit(u32, u32);
extern void Battle_MoveCameraToUnitAndWait(u32, u32, u32, DirectionSelectionTaskYieldView *);
extern BOOL Battle_UsesAutomaticUnitCommandInput(u32);
extern void UiTextPanel_Show(u32, u32, u32, u32);
extern void UiTextPanel_SetNormalBrightnessById(u32, u32);
extern void BattleVisual_LoadDirectionCursorFrame(UnitDirectionCursorStateView *, DirectionSelectionTaskYieldView *);
extern void Task_WaitForInputOrTimeout(DirectionSelectionTaskYieldView *, u32, u32, u32, u32);
extern void UnitActor_GetTilePosition(DirectionSelectionActorView *, u8 *, u8 *);
extern u8 Battle_GetDirectionTowardNearestFilteredUnitOrRandom(u32, u32, u32);
extern u8 Battle_GetPreferredUnitFacingDirection(u32, u32, u32);
extern void Battle_RemoveFirstActionCommand(u8 *);
extern u32 Pad_GetPressed(void);
extern u32 Battle_ApplyDirectionTouchInput(u32, DirectionSelectionActorView *, u8 *, u8 *);
extern void *SaveData_GetMenuOptionFlags(void);
extern void Sound_PlayMenuEffect(u32);
extern void UnitActor_QueueTurnByUnit(u32, u32, u32);
extern void UnitActor_QueueStateAnimationByUnit(u8 *, u32, u32);
extern BOOL UnitActor_IsQueueEmptyByUnit(u8 *, u32);
extern u8 *Unit_GetProperty(u32, u32);
extern void UiTextPanel_HideGroup(u32);
extern BOOL UnitActor_SwitchAnimation(u32, DirectionSelectionActorView *, u32, u32, u32, u32, u32);
extern void SpriteFrame_FreeRuntimeAndClear(UnitDirectionCursorStateView *);
extern void Unit_SaveBattleSlotDirection(u8 *);
u32 Battle_RunUnitDirectionSelection(u32 actorManager, DirectionSelectionActorView *unitActor, u32 c, u32 cancelEnabled, u32 unitWindowSelectionEnabled, DirectionSelectionTaskYieldView *taskContext)
{
    u8 *battleContext;
    u8 currentDirection;
    u32 r4, touchInputMask, effectiveInputMask, initialAnimationId, initialDirection, savedCursorMode;
    struct { u8 preferredFacingTileY; u8 preferredFacingTileX; u8 nearestUnitTileY; u8 nearestUnitTileX; u8 requestedDirection; u8 touchAnchorDirection; u8 pad[2]; UnitDirectionCursorStateView cursorState; } directionSelectionWorkspace;
    MI_CpuFill8(&directionSelectionWorkspace.cursorState, 0, 0x10);
    battleContext = Battle_GetContext();
    battleContext[0xc93c] = (s8)battleContext[0xc93c] + 1;
    currentDirection = UnitActor_GetDirection(unitActor);
    if (unitActor->animationEntry == 0) initialAnimationId = 1; else initialAnimationId = *(u16 *)(unitActor->animationEntry->spriteAnimation + 0x14a);
    savedCursorMode = MapCursor_GetMode();
    MapCursor_SetMode(0);
    if (unitWindowSelectionEnabled) Battle_SetUnitWindowSelectionFromUnit(UnitActor_GetUnit(unitActor), 1);
    Battle_MoveCameraToUnitAndWait(actorManager, UnitActor_GetUnit(unitActor), c, taskContext);
    if (!Battle_UsesAutomaticUnitCommandInput(UnitActor_GetUnit(unitActor))) {
        UiTextPanel_Show(0, 3, 0x23de, 0);
        UiTextPanel_SetNormalBrightnessById(3, cancelEnabled);
    }
    taskContext->yield(1);
    BattleVisual_LoadDirectionCursorFrame(&directionSelectionWorkspace.cursorState, taskContext);
    battleContext = Battle_GetContext();
    *(UnitDirectionCursorStateView **)(battleContext + 0xc920) = &directionSelectionWorkspace.cursorState;
    directionSelectionWorkspace.requestedDirection = currentDirection;
    directionSelectionWorkspace.touchAnchorDirection = currentDirection;
    directionSelectionWorkspace.cursorState.selectedDirection = currentDirection;
    {
        u16 projectedXBits = unitActor->projectedX;
        u16 projectedYBits = unitActor->projectedY;
        initialDirection = currentDirection;
        directionSelectionWorkspace.cursorState.screenY = projectedYBits;
        directionSelectionWorkspace.cursorState.screenX = projectedXBits;
        directionSelectionWorkspace.cursorState.projectedDepth = unitActor->projectedDepth;
        directionSelectionWorkspace.cursorState.screenY = directionSelectionWorkspace.cursorState.screenY - 0x20;
    }
    for (;;) {
        if (Battle_UsesAutomaticUnitCommandInput(UnitActor_GetUnit(unitActor))) {
            r4 = 0;
            Task_WaitForInputOrTimeout(taskContext, 4, 1, 0xa9, r4);
            effectiveInputMask = 1;
            battleContext = Battle_GetContext();
            directionSelectionWorkspace.requestedDirection = *(u8 *)(*(u32 *)(battleContext + 0xc92c) + 0x1a);
            if (directionSelectionWorkspace.requestedDirection == 0xff) {
                UnitActor_GetTilePosition(unitActor, &directionSelectionWorkspace.nearestUnitTileX, &directionSelectionWorkspace.nearestUnitTileY);
                directionSelectionWorkspace.requestedDirection = Battle_GetDirectionTowardNearestFilteredUnitOrRandom(UnitActor_GetUnit(unitActor), directionSelectionWorkspace.nearestUnitTileX, directionSelectionWorkspace.nearestUnitTileY);
            } else if (directionSelectionWorkspace.requestedDirection == 0xfe) {
                UnitActor_GetTilePosition(unitActor, &directionSelectionWorkspace.preferredFacingTileX, &directionSelectionWorkspace.preferredFacingTileY);
                directionSelectionWorkspace.requestedDirection = Battle_GetPreferredUnitFacingDirection(UnitActor_GetUnit(unitActor), directionSelectionWorkspace.preferredFacingTileX, directionSelectionWorkspace.preferredFacingTileY);
            }
            Battle_RemoveFirstActionCommand(Battle_GetContext());
        } else {
            effectiveInputMask = Pad_GetPressed();
            if (!(effectiveInputMask & 0xf0)) touchInputMask = Battle_ApplyDirectionTouchInput(0, unitActor, &directionSelectionWorkspace.requestedDirection, &directionSelectionWorkspace.touchAnchorDirection);
            if (touchInputMask != 0) { effectiveInputMask = touchInputMask; goto dpad; }
        }
        if (!((Fl *)SaveData_GetMenuOptionFlags())->f0) {
dpad:
            if (effectiveInputMask & 0x20) directionSelectionWorkspace.requestedDirection = 1;
            else if (effectiveInputMask & 0x10) directionSelectionWorkspace.requestedDirection = 2;
            else if (effectiveInputMask & 0x40) directionSelectionWorkspace.requestedDirection = 3;
            else if (effectiveInputMask & 0x80) directionSelectionWorkspace.requestedDirection = 0;
        } else {
            if (effectiveInputMask & 0x20) directionSelectionWorkspace.requestedDirection = 0;
            else if (effectiveInputMask & 0x10) directionSelectionWorkspace.requestedDirection = 3;
            else if (effectiveInputMask & 0x40) directionSelectionWorkspace.requestedDirection = 1;
            else if (effectiveInputMask & 0x80) directionSelectionWorkspace.requestedDirection = 2;
        }
        r4 = directionSelectionWorkspace.requestedDirection;
        directionSelectionWorkspace.cursorState.selectedDirection = r4;
        if (currentDirection != r4) {
            currentDirection = r4;
            directionSelectionWorkspace.touchAnchorDirection = 0xff;
            Sound_PlayMenuEffect(6);
            UnitActor_QueueTurnByUnit(UnitActor_GetUnit(unitActor), r4, 0);
            battleContext = Battle_GetContext();
            UnitActor_QueueStateAnimationByUnit(battleContext + 0x1b8 + 0x9c00, UnitActor_GetUnit(unitActor), 0);
            r4 = 1;
            for (;;) {
                battleContext = Battle_GetContext();
                if (UnitActor_IsQueueEmptyByUnit(battleContext + 0x1b8 + 0x9c00, UnitActor_GetUnit(unitActor))) break;
                taskContext->yield(r4);
            }
        }
        if (effectiveInputMask & 1) {
            if (Battle_UsesAutomaticUnitCommandInput(UnitActor_GetUnit(unitActor))) taskContext->yield(0x10);
            Unit_GetProperty(UnitActor_GetUnit(unitActor), 1)[10] = directionSelectionWorkspace.requestedDirection;
            if (unitWindowSelectionEnabled) Battle_SetUnitWindowSelectionFromUnit(0, 1);
            UiTextPanel_HideGroup(0);
            Sound_PlayMenuEffect(1);
            r4 = 1;
            break;
        } else if (effectiveInputMask & 2) {
            if (cancelEnabled == 0) {
                Sound_PlayMenuEffect(0xa);
            } else {
                r4 = 1;
                for (;;) {
                    if (UnitActor_SwitchAnimation(actorManager, unitActor, initialAnimationId, initialDirection, 0, 0, 0)) break;
                    taskContext->yield(r4);
                }
                UiTextPanel_HideGroup(0);
                Sound_PlayMenuEffect(4);
                MapCursor_SetMode(savedCursorMode);
                r4 = 0;
                break;
            }
        }
        taskContext->yield(1);
    }
    battleContext = Battle_GetContext();
    *(u32 *)(battleContext + 0xc920) = 0;
    taskContext->yield(1);
    SpriteFrame_FreeRuntimeAndClear(&directionSelectionWorkspace.cursorState);
    battleContext = Battle_GetContext();
    battleContext[0xc93c] = (s8)battleContext[0xc93c] - 1;
    if (r4) Unit_SaveBattleSlotDirection(Unit_GetProperty(UnitActor_GetUnit(unitActor), 1));
    return r4;
}
