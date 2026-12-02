#include "menu_graphics_unit_strip_transition.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#include "unit.h"
#include "battle_context.h"
#include "event_script_task.h"
extern u32 EventScript_QueueUnitAnimation(Unit *unit, u32 animationId, u32 direction, u32 looping, u32 forceLayerPalettes, u32 skipTrailingWait);
extern u32 EventScript_QueueUnitTurn(Unit *unit, u32 direction);
extern s32 Efx_RequestUnitTransitionResource(void);
extern s32 Efx_GetHandleStatus(u32 handle);
extern s32 Efx_IsHandleSequenceActive(u32 handle, u32 selector);
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
extern void EfxPool_CreateInstanceWithInitialData(u32 handle, void *initialData, u32 initialDataSize);
extern void EfxPool_StartSequenceThunk(u32 handle, u32 sequenceSelector);
extern void EventScript_SetUnitOpacityEnabled(Unit *unit, u32 opacityEnabled, u32 useAlphaFactor);
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *actorManager, u32 unit);
extern s32 EventScript_GetUnitAppearanceValue(Unit *unit, u32 appearanceKind);
extern void LineStepper_Init(void *stepper, s32 startX, s32 startY, s32 endX, s32 endY);
extern void LineStepper_Step(void *stepper);
extern s32 LineStepper_IsDone(void *stepper);
extern void UnitActor_GetWorldPositionByUnit(Unit *unit, s16 *worldXOut, s16 *worldHeightOut, s16 *worldZOut);
extern void UnitActor_SetWorldPositionByUnit(Unit *unit, s32 worldX, s32 worldHeight, s32 worldZ);
extern void EventScript_SetUnitAppearance(Unit *unit, u32 appearanceKind, u32 appearanceValue);
extern s32 Battle_AreResourceAndActorQueuesEmpty(void);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void BitArray_Set(u32 bitArray, u32 bitIndex, u32 bitValue);
extern void Battle_RebuildUnitOrderByMode(u32 rebuildMode);
extern u32 Unit_GetBattleSlotProperty(Unit *unit, u32 propertyId);
extern void SaveData_SetByteVariable(u32 variableIndex, u32 value);
extern s32 Unit_TestFlagSafe(Unit *unit, u32 flagIndex);
extern void Unit_RemoveFromBattleWithActor(Unit *unit);
static inline u32 chk(Unit *unit, u32 flagMask) { return (Unit_GetProperty(unit, 8) & flagMask) != 0; }
void EventScript_UpdateUnitRemovalTask(TaskRecord *task)
{
    EventScriptTaskContext *removalContext = task->context;
    Unit *unit;
    s32 axisStart, axisEnd;
    u32 unitFlagsBit6Clear, unitFlagsBit6Set, restoreKoFlag;
    struct { u8 unitSlotIndexPlusOne; u8 pad; s16 z; s16 y; s16 x; } worldPositionBuffer;
    if (removalContext == 0) return;
    switch (removalContext->state) {
    case 0:
        unit = (Unit *)removalContext->unit;
        if (removalContext->unitRemoval.useTransitionEfx != 0) {
            removalContext->unitRemoval.queuedAnimationUnit = EventScript_QueueUnitAnimation(unit, 0, removalContext->unitRemoval.direction, 0, 0, 0);
            removalContext->state = 4;
            removalContext->unitRemoval.stateAfterAnimation = 1;
            return;
        }
        removalContext->unitRemoval.queuedAnimationUnit = EventScript_QueueUnitTurn(unit, removalContext->unitRemoval.direction);
        if (removalContext->unitRemoval.queuedAnimationUnit == 0) {
            if (removalContext->unitRemoval.moveDistance == 0) { removalContext->state = 9; return; }
            removalContext->state = 6;
            return;
        }
        removalContext->state = 4;
        removalContext->unitRemoval.stateAfterAnimation = 6;
        break;
    case 1:
        removalContext->unitRemoval.transitionEfxHandle = Efx_RequestUnitTransitionResource();
        removalContext->state = 2;
        break;
    case 2: {
        if (Efx_GetHandleStatus(removalContext->unitRemoval.transitionEfxHandle) != 2) return;
        worldPositionBuffer.unitSlotIndexPlusOne = Unit_GetProperty((Unit *)removalContext->unit, 2);
        EfxPool_CreateInstanceWithInitialData(removalContext->unitRemoval.transitionEfxHandle, &worldPositionBuffer.unitSlotIndexPlusOne, 1);
        EfxPool_StartSequenceThunk(removalContext->unitRemoval.transitionEfxHandle, 3);
        removalContext->state = 3;
        break;
    }
    case 3: {
        unit = (Unit *)removalContext->unit;
        if (Efx_IsHandleSequenceActive(removalContext->unitRemoval.transitionEfxHandle, 3) != 0) return;
        EventScript_SetUnitOpacityEnabled(unit, 0, 0);
        removalContext->state = 9;
        break;
    }
    case 4: {
        u32 queuedAnimationUnit = removalContext->unitRemoval.queuedAnimationUnit;
        if (queuedAnimationUnit == 0) {
            removalContext->state = removalContext->unitRemoval.stateAfterAnimation;
            return;
        }
        if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, queuedAnimationUnit) == 0) return;
        removalContext->unitRemoval.queuedAnimationUnit = 0;
        removalContext->state = removalContext->unitRemoval.stateAfterAnimation;
        break;
    }
    case 6:
        unit = (Unit *)removalContext->unit;
        removalContext->unitRemoval.queuedAnimationUnit = EventScript_QueueUnitAnimation(unit, 1, removalContext->unitRemoval.direction, 1, 0, 0);
        removalContext->state = 4;
        removalContext->unitRemoval.stateAfterAnimation = 5;
        break;
    case 5: {
        unit = (Unit *)removalContext->unit;
        LineStepper_Init(&removalContext->unitRemoval.appearanceStepper, EventScript_GetUnitAppearanceValue(unit, 0), 0, 0, 0x10);
        axisStart = 0;
        axisEnd = 0;
        UnitActor_GetWorldPositionByUnit(unit, &worldPositionBuffer.x, &worldPositionBuffer.y, &worldPositionBuffer.z);
        switch (removalContext->unitRemoval.direction) {
        case 0: axisStart = worldPositionBuffer.z; axisEnd = (s16)(axisStart + removalContext->unitRemoval.moveDistance); break;
        case 2: axisStart = worldPositionBuffer.x; axisEnd = (s16)(axisStart + removalContext->unitRemoval.moveDistance); break;
        case 3: axisStart = worldPositionBuffer.z; axisEnd = (s16)(axisStart - removalContext->unitRemoval.moveDistance); break;
        case 1: axisStart = worldPositionBuffer.x; axisEnd = (s16)(axisStart - removalContext->unitRemoval.moveDistance); break;
        }
        LineStepper_Init(&removalContext->unitRemoval.axisStepper, axisStart, 0, axisEnd, 0x10);
        removalContext->state = 7;
        break;
    }
    case 7: {
        unit = (Unit *)removalContext->unit;
        LineStepper_Step(&removalContext->unitRemoval.appearanceStepper);
        EventScript_SetUnitAppearance(unit, 0, removalContext->unitRemoval.appearanceStepper.currentX & 0xff);
        LineStepper_Step(&removalContext->unitRemoval.axisStepper);
        UnitActor_GetWorldPositionByUnit(unit, &worldPositionBuffer.x, &worldPositionBuffer.y, &worldPositionBuffer.z);
        switch (removalContext->unitRemoval.direction) {
        case 0: worldPositionBuffer.z = removalContext->unitRemoval.axisStepper.currentX; break;
        case 2: worldPositionBuffer.x = removalContext->unitRemoval.axisStepper.currentX; break;
        case 3: worldPositionBuffer.z = removalContext->unitRemoval.axisStepper.currentX; break;
        case 1: worldPositionBuffer.x = removalContext->unitRemoval.axisStepper.currentX; break;
        }
        UnitActor_SetWorldPositionByUnit(unit, worldPositionBuffer.x, worldPositionBuffer.y, worldPositionBuffer.z);
        if (LineStepper_IsDone(&removalContext->unitRemoval.appearanceStepper) == 0) return;
        if (LineStepper_IsDone(&removalContext->unitRemoval.axisStepper) != 0) removalContext->state = 9;
        break;
    }
    case 9: {
        unit = (Unit *)removalContext->unit;
        unitFlagsBit6Clear = 1;
        if (Battle_AreResourceAndActorQueuesEmpty() == 0) return;
        unitFlagsBit6Set = (Unit_GetProperty(unit, 8) & 0x40) ? unitFlagsBit6Clear : 0;
        if (unitFlagsBit6Set != 0) unitFlagsBit6Clear = 0;
        if (unitFlagsBit6Clear != 0 && MenuGraphics_GetUnitStripState() == 1) {
            BitArray_Set(Unit_GetProperty(unit, 0x27), 1, 1);
            Battle_RebuildUnitOrderByMode(0);
            removalContext->unitRemoval.stripTransitionUnit = (u32)unit;
            if (chk(unit, 0x800)) MenuGraphics_StartUnitStripUnitListTransition(&removalContext->unitRemoval.stripTransitionUnit, 1, 0);
            else MenuGraphics_StartUnitStripUnitListTransition(&removalContext->unitRemoval.stripTransitionUnit, 1, 1);
            removalContext->state = 8;
        } else {
            removalContext->state = 10;
        }
        break;
    }
    case 8:
        if (MenuGraphics_GetUnitStripState() == 1) removalContext->state = 10;
        break;
    case 10: {
        unit = (Unit *)removalContext->unit;
        restoreKoFlag = 0;
        if (chk(unit, 0x800)) {
            if (unit->battleSlotNumber != 0) {
                u16 variableIndex = unit->battleSlotNumber + 0x194;
                SaveData_SetByteVariable(variableIndex, Unit_GetBattleSlotProperty(unit, 0x3b) & 0xff);
            }
            if (Unit_TestFlagSafe(unit, 1) != 0) {
                BitArray_Set(Unit_GetProperty(unit, 0x27), 1, 0);
                restoreKoFlag = 1;
            }
        }
        Unit_RemoveFromBattleWithActor(unit);
        if (restoreKoFlag != 0) BitArray_Set(Unit_GetProperty(unit, 0x27), 1, 1);
        EventScript_FinalizeTaskContext(task);
        break;
    }
    }
}
