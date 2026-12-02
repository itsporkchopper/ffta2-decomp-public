#include "types.h"

typedef struct {
    u8 entryMode;
    u8 unknown[3];
    s32 initialSelectedUnit;
} PartyMenuEntryState;

typedef struct {
    u8 unknown[8];
    s32 phase;
} PartyMenuTask;

PartyMenuEntryState gPartyMenuEntryModeAndInitialUnitStorage;

void PartyMenu_SetInitialSelectedUnit(s32 initialSelectedUnit);
void PartyMenu_SetSceneMusicEnabled(u8 sceneMusicEnabled);
void PartyMenu_SetEntryMode(u8 entryMode);
extern u8 *UnitRoster_GetArray(void);
extern void Scene_SetMenuTaskHandle(s32 menuTaskHandle);

extern char abs_0000000b[];
extern void Overlay_LoadById(s32, s32);
extern void Overlay_UnloadById(s32);
extern u16 *Scene_GetPreviousState(void);
extern s32 EventScript_GetOriginSceneSelector(void);
extern void EventScript_SetOriginSceneSelector(s32);
extern void EventScript_SetSkipSceneLocalResetFlag(s32);
extern s32 EventScript_QueueSceneEntry(s32);
extern void EventScript_PopQueuedScript(void);
extern void EventScript_Enqueue(s32);
extern void Scene_RequestChange(s32);
extern void PartyMenu_StepSceneOverlay(PartyMenuTask *);
extern void Task_Kill(PartyMenuTask *);
extern void PartyMenu_StepItemMenuOverlay(PartyMenuTask *);
extern void PartyMenu_StepUnitMenuOverlay(PartyMenuTask *);
extern s32 Scene_GetMenuTaskHandle(void);
extern PartyMenuTask *Task_Create(s32, void *, s32, s32);
extern u8 gPartyMenuSceneMusicEnabledStorage;

void PartyMenu_RunSceneTask(PartyMenuTask *task)
{
    u16 *previousScene;
    s32 returnSceneId;

    switch (task->phase) {
    case 0:
        PartyMenu_SetSceneMusicEnabled(1);
        if (gPartyMenuEntryModeAndInitialUnitStorage.entryMode == 3 || gPartyMenuEntryModeAndInitialUnitStorage.entryMode == 7) {
            PartyMenu_SetEntryMode(0);
        }
        if (gPartyMenuEntryModeAndInitialUnitStorage.entryMode == 0 || gPartyMenuEntryModeAndInitialUnitStorage.entryMode == 5) {
            PartyMenu_SetInitialSelectedUnit((s32)UnitRoster_GetArray());
        }
        if ((u8)(gPartyMenuEntryModeAndInitialUnitStorage.entryMode + 0xfc) <= 1) {
            PartyMenu_SetSceneMusicEnabled(0);
        }
        task->phase = 3;
        Overlay_LoadById((s32)abs_0000000b, 1);
        return;
    case 1:
        previousScene = Scene_GetPreviousState();
        returnSceneId = *previousScene;
        task->phase = 2;
        if (EventScript_GetOriginSceneSelector() == 10) {
            returnSceneId = 4;
            EventScript_SetOriginSceneSelector(0);
        } else if (returnSceneId == 2) {
            switch (previousScene[1]) {
            case 3:
                EventScript_SetSkipSceneLocalResetFlag(1);
                returnSceneId = EventScript_QueueSceneEntry(3);
                break;
            case 4:
                EventScript_SetSkipSceneLocalResetFlag(1);
                returnSceneId = EventScript_QueueSceneEntry(4);
                EventScript_PopQueuedScript();
                EventScript_Enqueue(8);
                break;
            case 6:
                EventScript_SetSkipSceneLocalResetFlag(1);
                returnSceneId = EventScript_QueueSceneEntry(6);
                EventScript_PopQueuedScript();
                EventScript_Enqueue(8);
                break;
            }
        }
        Overlay_UnloadById((s32)abs_0000000b);
        PartyMenu_SetEntryMode(0);
        Scene_RequestChange(returnSceneId);
        return;
    default:
        PartyMenu_StepSceneOverlay(task);
        return;
    }
}

void PartyMenu_RunOverlayTask(PartyMenuTask *task)
{
    switch (task->phase) {
    case 0:
        task->phase = 3;
        Overlay_LoadById((s32)abs_0000000b, 1);
        return;
    case 2:
        task->phase = 1;
        Task_Kill(task);
        Scene_SetMenuTaskHandle(0);
        Overlay_UnloadById((s32)abs_0000000b);
        return;
    default:
        if (gPartyMenuEntryModeAndInitialUnitStorage.entryMode == 7) {
            PartyMenu_StepItemMenuOverlay(task);
        } else {
            PartyMenu_StepUnitMenuOverlay(task);
        }
        return;
    }
}

void PartyMenu_StartOverlayTaskIfAbsent(s32 initialSelectedUnit, s32 openUnitMenu)
{
    PartyMenuTask *task;
    if (Scene_GetMenuTaskHandle() != 0) return;
    task = Task_Create(0, PartyMenu_RunOverlayTask, 0, 0xb0);
    task->phase = 0;
    Scene_SetMenuTaskHandle((s32)task);
    if (openUnitMenu != 0) {
        PartyMenu_SetInitialSelectedUnit(initialSelectedUnit);
        gPartyMenuEntryModeAndInitialUnitStorage.entryMode = 3;
    } else {
        PartyMenu_SetInitialSelectedUnit(0);
        gPartyMenuEntryModeAndInitialUnitStorage.entryMode = 7;
    }
}

s32 PartyMenu_IsMenuTaskAbsent(void)
{
    return Scene_GetMenuTaskHandle() == 0;
}

s32 PartyMenu_GetInitialSelectedUnit(void)
{
    return gPartyMenuEntryModeAndInitialUnitStorage.initialSelectedUnit;
}

void PartyMenu_SetInitialSelectedUnit(s32 initialSelectedUnit)
{
    gPartyMenuEntryModeAndInitialUnitStorage.initialSelectedUnit = initialSelectedUnit;
}

u8 PartyMenu_IsSceneMusicEnabled(void)
{
    return gPartyMenuSceneMusicEnabledStorage;
}

void PartyMenu_SetSceneMusicEnabled(u8 sceneMusicEnabled)
{
    gPartyMenuSceneMusicEnabledStorage = sceneMusicEnabled;
}

u8 PartyMenu_GetEntryMode(void)
{
    return gPartyMenuEntryModeAndInitialUnitStorage.entryMode;
}

void PartyMenu_SetEntryMode(u8 entryMode)
{
    gPartyMenuEntryModeAndInitialUnitStorage.entryMode = entryMode;
}
