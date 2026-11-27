#include "types.h"
extern char abs_0000000b[];

typedef struct { u8 b0; u8 pad[3]; s32 f4; } E9C;
typedef struct { u8 pad[8]; s32 f8; } T;
extern E9C gPartyMenuEntryModeAndInitialUnitStorage;
extern void PartyMenu_SetSceneMusicEnabled(s32);
extern void PartyMenu_SetEntryMode(s32);
extern void UnitRoster_GetArray(void);
extern void PartyMenu_SetInitialSelectedUnit(void);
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
extern void PartyMenu_StepSceneOverlay(T *);

void PartyMenu_RunSceneTask(T *t)
{
    u16 *p;
    s32 r;

    switch (t->f8) {
    case 0:
        PartyMenu_SetSceneMusicEnabled(1);
        if (gPartyMenuEntryModeAndInitialUnitStorage.b0 == 3 || gPartyMenuEntryModeAndInitialUnitStorage.b0 == 7) {
            PartyMenu_SetEntryMode(0);
        }
        if (gPartyMenuEntryModeAndInitialUnitStorage.b0 == 0 || gPartyMenuEntryModeAndInitialUnitStorage.b0 == 5) {
            UnitRoster_GetArray();
            PartyMenu_SetInitialSelectedUnit();
        }
        if ((u8)(gPartyMenuEntryModeAndInitialUnitStorage.b0 + 0xfc) <= 1) {
            PartyMenu_SetSceneMusicEnabled(0);
        }
        t->f8 = 3;
        Overlay_LoadById((s32)abs_0000000b, 1);
        return;
    case 1:
        p = Scene_GetPreviousState();
        r = *p;
        t->f8 = 2;
        if (EventScript_GetOriginSceneSelector() == 10) {
            r = 4;
            EventScript_SetOriginSceneSelector(0);
        } else if (r == 2) {
            switch (p[1]) {
            case 3:
                EventScript_SetSkipSceneLocalResetFlag(1);
                r = EventScript_QueueSceneEntry(3);
                break;
            case 4:
                EventScript_SetSkipSceneLocalResetFlag(1);
                r = EventScript_QueueSceneEntry(4);
                EventScript_PopQueuedScript();
                EventScript_Enqueue(8);
                break;
            case 6:
                EventScript_SetSkipSceneLocalResetFlag(1);
                r = EventScript_QueueSceneEntry(6);
                EventScript_PopQueuedScript();
                EventScript_Enqueue(8);
                break;
            }
        }
        Overlay_UnloadById((s32)abs_0000000b);
        PartyMenu_SetEntryMode(0);
        Scene_RequestChange(r);
        return;
    default:
        PartyMenu_StepSceneOverlay(t);
        return;
    }
}
