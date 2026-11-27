#pragma opt_lifetimes off
#include "types.h"
typedef struct {
    u8 pad[8]; u8 *unit; u8 pad2; u8 state; u8 pad3[2];
    s16 entranceAxisPosition; u8 e1pad[0x2a];
    u32 queuedAnimationUnit; u32 transitionEfxHandle;
    u8 assignedSelector, placementTemplateIndex, tileX, tileY, entranceDirection, entranceOffset, f4a, useTransitionEfx, moveViewToEntrance, entranceSoundSelector, postViewDelayCount, stateAfterAnimation;
} UnitEntranceTaskContext;
typedef struct { u32 pad; u32 pad2; UnitEntranceTaskContext *entranceContext; } UnitEntranceTaskView;
extern s32 Battle_HasUnitPlacementCapacity(s32 a);
extern u8 *Unit_FindOrCreateFromEventTemplate(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void Unit_AssignUnusedSelector(u32 a, u32 b);
extern u32 Unit_GetProperty(u8 *h, u32 a);
extern s32 Battle_AreResourceAndActorQueuesEmpty(void);
extern u32 Map_GetTileHeight(u32 a, u32 b);
extern void Map_ProjectTilePosition(s16 *screenXOut, s16 *screenYOut, s16 *depthOut, u32 tileX, u32 tileHeight, u32 tileY);
extern s32 EventScript_MoveMapView(s32 a, s32 b, u32 c, u32 d);
extern s32 EventScript_IsMapViewMoveDone(void);
extern u32 Efx_RequestUnitTransitionResource();
extern s32 Efx_GetHandleStatus(u32 a);
extern s32 Efx_IsHandleSequenceActive(u32 a, u32 b);
extern void EfxPool_CreateInstanceWithInitialData(u32 a, void *b, u32 c);
extern void EfxPool_StartSequenceThunk(u32 a, u32 b);
extern void EventScript_SetUnitOpacityEnabled(u8 *h, u32 a, u32 b);
extern void LineStepper_Init(void *p, s32 a, s32 b, s32 c, s32 d);
extern void LineStepper_Step(void *p);
extern s32 LineStepper_IsDone(void *p);
extern void EventScript_SetUnitAppearance(u8 *h, u32 a, u32 b);
extern void UnitActor_GetWorldPositionByUnit(u8 *unit, s16 *worldXOut, s16 *worldHeightOut, s16 *worldZOut);
extern void UnitActor_SetWorldPositionByUnit(u8 *unit, s32 worldX, s32 worldHeight, s32 worldZ);
extern u32 EventAudio_GetPlayer(u32 a);
extern void SndPlayer_Start(u32 a, u32 b);
extern u32 EventScript_QueueUnitStateAnimation(u8 *h, u32 a);
extern void *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *a, u32 b);
extern void EventScript_SyncUnitActorDirectionAndPlacement(u8 *h);
extern s32 SaveData_GetFlag(u32 a);
extern void Battle_SetUnitReadinessToOneHundred(u8 *h);
extern u32 SaveData_GetByteVariable(u32 a);
extern void Battle_SetUnitAiProgramOverride(u8 *h, u32 a, u32 b);
extern s32 MenuGraphics_AppendUnitResourceLoad(u8 *h);
extern void Unit_AssignNumber(u8 *h);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void EventScript_FinalizeTaskContext(UnitEntranceTaskView *s);
static inline u32 chk(u8 *h, u32 m) { return (Unit_GetProperty(h, 8) & m) != 0; }
void EventScript_UpdateUnitEntranceTask(UnitEntranceTaskView *task)
{
    UnitEntranceTaskContext *entranceContext = task->entranceContext;
    u8 *unit;
    u32 f, g, t;
    struct { u8 unitSlotIndexPlusOne; u8 pad; s16 z; s16 y; s16 x; } L;
    if (entranceContext == 0) return;
    switch (entranceContext->state) {
    case 0:
        if (Battle_HasUnitPlacementCapacity(-1) == 0) {
            entranceContext->state = 14;
            return;
        }
        unit = Unit_FindOrCreateFromEventTemplate(entranceContext->placementTemplateIndex, 0x40, entranceContext->tileX, entranceContext->tileY, entranceContext->entranceDirection);
        if (entranceContext->assignedSelector != 0) Unit_AssignUnusedSelector(entranceContext->assignedSelector, (Unit_GetProperty(unit, 2) + 0x7f) & 0xff);
        entranceContext->unit = unit;
        entranceContext->state = 1;
        break;
    case 1:
        if (Battle_AreResourceAndActorQueuesEmpty() == 0) return;
        if (entranceContext->moveViewToEntrance != 0) {
            u32 tileY = entranceContext->tileY;
            u32 tileHeight = Map_GetTileHeight(entranceContext->tileX, tileY);
            Map_ProjectTilePosition(&L.x, &L.y, &L.z, entranceContext->tileX, tileHeight, tileY);
            L.x -= 0x80;
            L.y -= 0x74;
            if (EventScript_MoveMapView(L.x, L.y, 1, 0xc) != 0x10) entranceContext->state = 2; else entranceContext->state = 4;
        } else {
            entranceContext->state = 4;
        }
        break;
    case 2:
        if (EventScript_IsMapViewMoveDone() == 0) return;
        entranceContext->postViewDelayCount = 0;
        entranceContext->state = 3;
        break;
    case 3: {
        u32 previousDelayCount = entranceContext->postViewDelayCount;
        entranceContext->postViewDelayCount = previousDelayCount + 1;
        if (previousDelayCount > 0x20) entranceContext->state = 4;
        break;
    }
    case 4:
        if (entranceContext->useTransitionEfx != 0) entranceContext->state = 5; else entranceContext->state = 8;
        break;
    case 5:
        entranceContext->transitionEfxHandle = Efx_RequestUnitTransitionResource();
        entranceContext->state = 6;
        break;
    case 6:
        if (Efx_GetHandleStatus(entranceContext->transitionEfxHandle) != 2) return;
        L.unitSlotIndexPlusOne = Unit_GetProperty(entranceContext->unit, 2);
        EfxPool_CreateInstanceWithInitialData(entranceContext->transitionEfxHandle, &L.unitSlotIndexPlusOne, 1);
        EfxPool_StartSequenceThunk(entranceContext->transitionEfxHandle, 2);
        entranceContext->state = 7;
        break;
    case 7:
        unit = entranceContext->unit;
        if (Efx_IsHandleSequenceActive(entranceContext->transitionEfxHandle, 2) != 0) return;
        EventScript_SetUnitOpacityEnabled(unit, 1, 0);
        entranceContext->state = 10;
        break;
    case 8: {
        s32 entranceAxisStart, entranceAxisEnd;
        unit = entranceContext->unit;
        LineStepper_Init((u8 *)entranceContext + 0x26, 0, 0, 0x1f, 0x10);
        EventScript_SetUnitAppearance(unit, 0, 0);
        UnitActor_GetWorldPositionByUnit(unit, &L.x, &L.y, &L.z);
        entranceAxisStart = 0;
        entranceAxisEnd = 0;
        switch (entranceContext->entranceDirection) {
        case 0: entranceAxisEnd = L.z; L.z = entranceAxisEnd - entranceContext->entranceOffset; entranceAxisStart = L.z; break;
        case 2: entranceAxisEnd = L.x; L.x = entranceAxisEnd - entranceContext->entranceOffset; entranceAxisStart = L.x; break;
        case 3: entranceAxisEnd = L.z; L.z = entranceAxisEnd + entranceContext->entranceOffset; entranceAxisStart = L.z; break;
        case 1: entranceAxisEnd = L.x; L.x = entranceAxisEnd + entranceContext->entranceOffset; entranceAxisStart = L.x; break;
        }
        LineStepper_Init((u8 *)entranceContext + 0x10, entranceAxisStart, 0, entranceAxisEnd, 0x10);
        UnitActor_SetWorldPositionByUnit(unit, L.x, L.y, L.z);
        EventScript_SetUnitOpacityEnabled(unit, 1, 0);
        if (entranceContext->entranceSoundSelector != 0) {
            u32 soundPlayer = EventAudio_GetPlayer(1);
            if (soundPlayer != 0) SndPlayer_Start(soundPlayer, entranceContext->entranceSoundSelector & 0x7f);
        }
        entranceContext->state = 9;
        break;
    }
    case 9:
        unit = entranceContext->unit;
        LineStepper_Step((u8 *)entranceContext + 0x26);
        EventScript_SetUnitAppearance(unit, 0, *(s16 *)((u8 *)entranceContext + 0x26) & 0xff);
        LineStepper_Step((u8 *)entranceContext + 0x10);
        UnitActor_GetWorldPositionByUnit(unit, &L.x, &L.y, &L.z);
        switch (entranceContext->entranceDirection) {
        case 0: L.z = *(s16 *)((u8 *)entranceContext + 0x10); break;
        case 2: L.x = *(s16 *)((u8 *)entranceContext + 0x10); break;
        case 3: L.z = *(s16 *)((u8 *)entranceContext + 0x10); break;
        case 1: L.x = *(s16 *)((u8 *)entranceContext + 0x10); break;
        }
        UnitActor_SetWorldPositionByUnit(unit, L.x, L.y, L.z);
        if (LineStepper_IsDone((u8 *)entranceContext + 0x26) == 0) return;
        if (LineStepper_IsDone((u8 *)entranceContext + 0x10) != 0) entranceContext->state = 10;
        break;
    case 10:
        entranceContext->queuedAnimationUnit = EventScript_QueueUnitStateAnimation(entranceContext->unit, 1);
        entranceContext->stateAfterAnimation = 0xc;
        entranceContext->state = 11;
        break;
    case 11: {
        u32 queuedAnimationUnit = entranceContext->queuedAnimationUnit;
        if (queuedAnimationUnit == 0) {
            entranceContext->state = entranceContext->stateAfterAnimation;
            return;
        }
        if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, queuedAnimationUnit) == 0) return;
        entranceContext->queuedAnimationUnit = 0;
        entranceContext->state = entranceContext->stateAfterAnimation;
        break;
    }
    case 12:
        unit = entranceContext->unit;
        f = 1;
        EventScript_SyncUnitActorDirectionAndPlacement(unit);
        t = (Unit_GetProperty(unit, 8) & 0x40) ? f : 0;
        if (t != 0) f = 0;
        if (f != 0 && SaveData_GetFlag(0x620) == 0) Battle_SetUnitReadinessToOneHundred(unit);
        g = 1;
        t = (Unit_GetProperty(unit, 8) & 1) ? g : 0;
        if (t == 0) {
            if (chk(unit, 4) == 0) g = 0;
        }
        if (g != 0 && SaveData_GetFlag(0x61d) != 0) {
            u8 *unitBattleSlot = (u8 *)Unit_GetProperty(unit, 1);
            u32 sv = *(u16 *)(unitBattleSlot + 0x18);
            u32 x1 = SaveData_GetByteVariable(0x174);
            u32 x2 = SaveData_GetByteVariable(0x175);
            Battle_SetUnitAiProgramOverride(unit, x1, x2);
            *(u16 *)(unitBattleSlot + 0x18) = sv;
        }
        if (f != 0 && MenuGraphics_GetUnitStripState() == 1) {
            entranceContext->state = 13;
            return;
        }
        entranceContext->state = 14;
        break;
    case 13:
        unit = entranceContext->unit;
        if (MenuGraphics_AppendUnitResourceLoad(unit) == 0) return;
        Unit_AssignNumber(unit);
        entranceContext->state = 14;
        break;
    case 14:
        EventScript_FinalizeTaskContext(task);
        break;
    }
}
