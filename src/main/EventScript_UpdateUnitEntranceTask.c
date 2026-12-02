#include "map_projection.h"
#pragma opt_lifetimes off
#include "battle_slot.h"
#include "unit.h"
#include "battle_context.h"
#include "event_script_task.h"
extern s32 Battle_HasUnitPlacementCapacity(s32 placementCapacity);
extern u8 *Unit_FindOrCreateFromEventTemplate(u32 eventTemplateIndex, u32 creationFlags, u32 tileX, u32 tileY, u32 direction);
extern void Unit_AssignUnusedSelector(u32 assignedSelector, u32 unitSelector);
extern u32 Unit_GetProperty(u8 *unit, u32 propertyId);
extern s32 Battle_AreResourceAndActorQueuesEmpty(void);
extern u8 Map_GetTileHeight(s32 tileX, s32 tileY);
extern s32 EventScript_MoveMapView(s32 viewX, s32 viewY, u32 moveMode, u32 stepCountOrSpeed);
extern s32 EventScript_IsMapViewMoveDone(void);
extern s32 Efx_RequestUnitTransitionResource(void);
extern s32 Efx_GetHandleStatus(u32 handle);
extern s32 Efx_IsHandleSequenceActive(u32 handle, u32 selector);
extern void EfxPool_CreateInstanceWithInitialData(u32 handle, void *initialData, u32 initialDataSize);
extern void EfxPool_StartSequenceThunk(u32 handle, u32 sequenceSelector);
extern void EventScript_SetUnitOpacityEnabled(u8 *unit, u32 opacityEnabled, u32 useAlphaFactor);
extern void LineStepper_Init(void *stepper, s32 startX, s32 startY, s32 endX, s32 endY);
extern void LineStepper_Step(void *stepper);
extern s32 LineStepper_IsDone(void *stepper);
extern void EventScript_SetUnitAppearance(u8 *unit, u32 appearanceKind, u32 appearanceValue);
extern void UnitActor_GetWorldPositionByUnit(u8 *unit, s16 *worldXOut, s16 *worldHeightOut, s16 *worldZOut);
extern void UnitActor_SetWorldPositionByUnit(u8 *unit, s32 worldX, s32 worldHeight, s32 worldZ);
extern u32 EventAudio_GetPlayer(u32 playerIndex);
extern void SndPlayer_Start(u32 player, u32 sequenceId);
extern u32 EventScript_QueueUnitStateAnimation(u8 *unit, u32 stateAnimationMode);
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *actorManager, u32 unit);
extern void EventScript_SyncUnitActorDirectionAndPlacement(u8 *unit);
extern s32 SaveData_GetFlag(u32 flagIndex);
extern void Battle_SetUnitReadinessToOneHundred(u8 *unit);
extern u32 SaveData_GetByteVariable(u32 variableIndex);
extern void Battle_SetUnitAiProgramOverride(u8 *unit, u32 aiOverrideArgument1, u32 aiOverrideArgument2);
extern s32 MenuGraphics_AppendUnitResourceLoad(u8 *unit);
extern void Unit_AssignNumber(u8 *unit);
extern s32 MenuGraphics_GetUnitStripState(void);
static inline u32 chk(u8 *unit, u32 flagMask) { return (Unit_GetProperty(unit, 8) & flagMask) != 0; }
void EventScript_UpdateUnitEntranceTask(TaskRecord *task)
{
    EventScriptTaskContext *entranceContext = task->context;
    u8 *unit;
    u32 unitFlagsBit6Clear, unitFlagsBit0Or2Set, flagTestResult;
    struct { u8 unitSlotIndexPlusOne; u8 pad; s16 z; s16 y; s16 x; } worldPositionBuffer;
    if (entranceContext == 0) return;
    switch (entranceContext->state) {
    case 0:
        if (Battle_HasUnitPlacementCapacity(-1) == 0) {
            entranceContext->state = 14;
            return;
        }
        unit = Unit_FindOrCreateFromEventTemplate(entranceContext->unitEntrance.placementTemplateIndex, 0x40, entranceContext->unitEntrance.tileX, entranceContext->unitEntrance.tileY, entranceContext->unitEntrance.entranceDirection);
        if (entranceContext->unitEntrance.assignedSelector != 0) Unit_AssignUnusedSelector(entranceContext->unitEntrance.assignedSelector, (Unit_GetProperty(unit, 2) + 0x7f) & 0xff);
        entranceContext->unit = (u32)unit;
        entranceContext->state = 1;
        break;
    case 1:
        if (Battle_AreResourceAndActorQueuesEmpty() == 0) return;
        if (entranceContext->unitEntrance.moveViewToEntrance != 0) {
            u32 tileY = entranceContext->unitEntrance.tileY;
            u8 tileHeight = Map_GetTileHeight(entranceContext->unitEntrance.tileX, tileY);
            Map_ProjectTilePosition(&worldPositionBuffer.x, &worldPositionBuffer.y, &worldPositionBuffer.z, entranceContext->unitEntrance.tileX, tileHeight, tileY);
            worldPositionBuffer.x -= 0x80;
            worldPositionBuffer.y -= 0x74;
            if (EventScript_MoveMapView(worldPositionBuffer.x, worldPositionBuffer.y, 1, 0xc) != 0x10) entranceContext->state = 2; else entranceContext->state = 4;
        } else {
            entranceContext->state = 4;
        }
        break;
    case 2:
        if (EventScript_IsMapViewMoveDone() == 0) return;
        entranceContext->unitEntrance.postViewDelayCount = 0;
        entranceContext->state = 3;
        break;
    case 3: {
        u32 previousDelayCount = entranceContext->unitEntrance.postViewDelayCount;
        entranceContext->unitEntrance.postViewDelayCount = previousDelayCount + 1;
        if (previousDelayCount > 0x20) entranceContext->state = 4;
        break;
    }
    case 4:
        if (entranceContext->unitEntrance.useTransitionEfx != 0) entranceContext->state = 5; else entranceContext->state = 8;
        break;
    case 5:
        entranceContext->unitEntrance.transitionEfxHandle = Efx_RequestUnitTransitionResource();
        entranceContext->state = 6;
        break;
    case 6:
        if (Efx_GetHandleStatus(entranceContext->unitEntrance.transitionEfxHandle) != 2) return;
        worldPositionBuffer.unitSlotIndexPlusOne = Unit_GetProperty((u8 *)entranceContext->unit, 2);
        EfxPool_CreateInstanceWithInitialData(entranceContext->unitEntrance.transitionEfxHandle, &worldPositionBuffer.unitSlotIndexPlusOne, 1);
        EfxPool_StartSequenceThunk(entranceContext->unitEntrance.transitionEfxHandle, 2);
        entranceContext->state = 7;
        break;
    case 7:
        unit = (u8 *)entranceContext->unit;
        if (Efx_IsHandleSequenceActive(entranceContext->unitEntrance.transitionEfxHandle, 2) != 0) return;
        EventScript_SetUnitOpacityEnabled(unit, 1, 0);
        entranceContext->state = 10;
        break;
    case 8: {
        s32 entranceAxisStart, entranceAxisEnd;
        unit = (u8 *)entranceContext->unit;
        LineStepper_Init(&entranceContext->unitEntrance.appearanceStepper, 0, 0, 0x1f, 0x10);
        EventScript_SetUnitAppearance(unit, 0, 0);
        UnitActor_GetWorldPositionByUnit(unit, &worldPositionBuffer.x, &worldPositionBuffer.y, &worldPositionBuffer.z);
        entranceAxisStart = 0;
        entranceAxisEnd = 0;
        switch (entranceContext->unitEntrance.entranceDirection) {
        case 0: entranceAxisEnd = worldPositionBuffer.z; worldPositionBuffer.z = entranceAxisEnd - entranceContext->unitEntrance.entranceOffset; entranceAxisStart = worldPositionBuffer.z; break;
        case 2: entranceAxisEnd = worldPositionBuffer.x; worldPositionBuffer.x = entranceAxisEnd - entranceContext->unitEntrance.entranceOffset; entranceAxisStart = worldPositionBuffer.x; break;
        case 3: entranceAxisEnd = worldPositionBuffer.z; worldPositionBuffer.z = entranceAxisEnd + entranceContext->unitEntrance.entranceOffset; entranceAxisStart = worldPositionBuffer.z; break;
        case 1: entranceAxisEnd = worldPositionBuffer.x; worldPositionBuffer.x = entranceAxisEnd + entranceContext->unitEntrance.entranceOffset; entranceAxisStart = worldPositionBuffer.x; break;
        }
        LineStepper_Init(&entranceContext->unitEntrance.axisStepper, entranceAxisStart, 0, entranceAxisEnd, 0x10);
        UnitActor_SetWorldPositionByUnit(unit, worldPositionBuffer.x, worldPositionBuffer.y, worldPositionBuffer.z);
        EventScript_SetUnitOpacityEnabled(unit, 1, 0);
        if (entranceContext->unitEntrance.entranceSoundSelector != 0) {
            u32 soundPlayer = EventAudio_GetPlayer(1);
            if (soundPlayer != 0) SndPlayer_Start(soundPlayer, entranceContext->unitEntrance.entranceSoundSelector & 0x7f);
        }
        entranceContext->state = 9;
        break;
    }
    case 9:
        unit = (u8 *)entranceContext->unit;
        LineStepper_Step(&entranceContext->unitEntrance.appearanceStepper);
        EventScript_SetUnitAppearance(unit, 0, entranceContext->unitEntrance.appearanceStepper.currentX & 0xff);
        LineStepper_Step(&entranceContext->unitEntrance.axisStepper);
        UnitActor_GetWorldPositionByUnit(unit, &worldPositionBuffer.x, &worldPositionBuffer.y, &worldPositionBuffer.z);
        switch (entranceContext->unitEntrance.entranceDirection) {
        case 0: worldPositionBuffer.z = entranceContext->unitEntrance.axisStepper.currentX; break;
        case 2: worldPositionBuffer.x = entranceContext->unitEntrance.axisStepper.currentX; break;
        case 3: worldPositionBuffer.z = entranceContext->unitEntrance.axisStepper.currentX; break;
        case 1: worldPositionBuffer.x = entranceContext->unitEntrance.axisStepper.currentX; break;
        }
        UnitActor_SetWorldPositionByUnit(unit, worldPositionBuffer.x, worldPositionBuffer.y, worldPositionBuffer.z);
        if (LineStepper_IsDone(&entranceContext->unitEntrance.appearanceStepper) == 0) return;
        if (LineStepper_IsDone(&entranceContext->unitEntrance.axisStepper) != 0) entranceContext->state = 10;
        break;
    case 10:
        entranceContext->unitEntrance.queuedAnimationUnit = EventScript_QueueUnitStateAnimation((u8 *)entranceContext->unit, 1);
        entranceContext->unitEntrance.stateAfterAnimation = 0xc;
        entranceContext->state = 11;
        break;
    case 11: {
        u32 queuedAnimationUnit = entranceContext->unitEntrance.queuedAnimationUnit;
        if (queuedAnimationUnit == 0) {
            entranceContext->state = entranceContext->unitEntrance.stateAfterAnimation;
            return;
        }
        if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, queuedAnimationUnit) == 0) return;
        entranceContext->unitEntrance.queuedAnimationUnit = 0;
        entranceContext->state = entranceContext->unitEntrance.stateAfterAnimation;
        break;
    }
    case 12:
        unit = (u8 *)entranceContext->unit;
        unitFlagsBit6Clear = 1;
        EventScript_SyncUnitActorDirectionAndPlacement(unit);
        flagTestResult = (Unit_GetProperty(unit, 8) & 0x40) ? unitFlagsBit6Clear : 0;
        if (flagTestResult != 0) unitFlagsBit6Clear = 0;
        if (unitFlagsBit6Clear != 0 && SaveData_GetFlag(0x620) == 0) Battle_SetUnitReadinessToOneHundred(unit);
        unitFlagsBit0Or2Set = 1;
        flagTestResult = (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) ? unitFlagsBit0Or2Set : 0;
        if (flagTestResult == 0) {
            if (chk(unit, 4) == 0) unitFlagsBit0Or2Set = 0;
        }
        if (unitFlagsBit0Or2Set != 0 && SaveData_GetFlag(0x61d) != 0) {
            BattleSlot *unitBattleSlot = (BattleSlot *)Unit_GetProperty(unit, 1);
            u32 savedAiProgramIndex = unitBattleSlot->aiProgramIndex;
            u32 aiOverrideArgument1 = SaveData_GetByteVariable(0x174);
            u32 aiOverrideArgument2 = SaveData_GetByteVariable(0x175);
            Battle_SetUnitAiProgramOverride(unit, aiOverrideArgument1, aiOverrideArgument2);
            unitBattleSlot->aiProgramIndex = savedAiProgramIndex;
        }
        if (unitFlagsBit6Clear != 0 && MenuGraphics_GetUnitStripState() == 1) {
            entranceContext->state = 13;
            return;
        }
        entranceContext->state = 14;
        break;
    case 13:
        unit = (u8 *)entranceContext->unit;
        if (MenuGraphics_AppendUnitResourceLoad(unit) == 0) return;
        Unit_AssignNumber(unit);
        entranceContext->state = 14;
        break;
    case 14:
        EventScript_FinalizeTaskContext(task);
        break;
    }
}
