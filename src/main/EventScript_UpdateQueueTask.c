#include "types.h"
typedef struct { u8 pad[8]; s32 st; } S;
typedef struct { u32 f0; } G;
typedef struct { u8 pad[0x36]; u8 f36; } D;
extern G *gEventScriptManagerControl;
extern D gEventScriptState;
extern void MapCursor_SetSuspended(s32);
extern s32 EventScript_PeekQueuedScript();
extern void EventScript_ReloadResourcesForProgramZero();
extern void EventScript_InitManager();
extern u32 EventScript_Start(u32);
extern u32 EventScript_GetOriginSceneId();
extern void EventScript_ResetQueueState();
extern void EventScript_ReleaseManager();
extern void EventScript_PopQueuedScript();
extern s32 EventScript_TryChangeSceneModeFourteenToNine();
extern void EventScript_RestartQueueFromSavedSelection();
extern s32 EventScript_GetQueueCount();
extern s32 Scene_GetCurrentId();
extern s32 EventScript_GetSceneActionMode();
extern void EventScript_RequestQueueStart();
extern void EventScript_SetSceneMode(s32);
extern void EventScript_ClearQueue();
extern void EventScript_ReleaseResourcesAndResetSelection(s32);
extern void EventScript_SetPendingSceneRequest(u32);
extern void EventScript_SetSceneTransitionState(s32);
extern s32 EventScript_GetTransitionResourceEntryId();

void EventScript_UpdateQueueTask(S *s)
{
    u32 r5;
    s32 r6;
    switch (s->st) {
    case 0:
        if (gEventScriptState.f36 != 1) return;
        MapCursor_SetSuspended(1);
        gEventScriptState.f36 = 2;
        s->st = 1;
        if (EventScript_PeekQueuedScript() != -1) return;
        EventScript_ReloadResourcesForProgramZero();
        return;
    case 1:
        EventScript_InitManager();
        gEventScriptManagerControl->f0 = EventScript_Start((u16)EventScript_PeekQueuedScript());
        gEventScriptState.f36 = 3;
        s->st = 3;
        return;
    case 2:
        break;
    case 3:
        if (gEventScriptManagerControl->f0 != 0) return;
        s->st = 4;
        gEventScriptState.f36 = 4;
        return;
    case 4:
        s->st = 5;
        return;
    case 5:
    {
    r5 = EventScript_GetOriginSceneId();
    r6 = 0;
    EventScript_ResetQueueState();
    EventScript_ReleaseManager();
    EventScript_PopQueuedScript();
    if (EventScript_TryChangeSceneModeFourteenToNine() != 0) {
        EventScript_RestartQueueFromSavedSelection();
        s->st = 0;
        return;
    }
    if (EventScript_GetQueueCount() != 0) {
        if (Scene_GetCurrentId() == 4) {
            if (EventScript_GetSceneActionMode() != 4) {
                r6 = 1;
            } else {
                EventScript_RequestQueueStart();
                EventScript_SetSceneMode(9);
            }
        } else {
            switch (r5) {
            default:
                EventScript_ClearQueue();
                r6 = 1;
                break;
            case 2:
            case 7:
                EventScript_RequestQueueStart();
                EventScript_SetSceneMode(9);
                break;
            }
        }
    } else {
        r6 = 1;
    }
    if (r6 != 0) {
        if (Scene_GetCurrentId() == 4) {
            if (EventScript_GetSceneActionMode() == 4) EventScript_ReleaseResourcesAndResetSelection(1);
        } else {
            switch (r5) {
            case 2:
                EventScript_SetPendingSceneRequest(r5);
                MapCursor_SetSuspended(0);
                if (EventScript_GetTransitionResourceEntryId() != 0) {
                    MapCursor_SetSuspended(1);
                    EventScript_SetSceneTransitionState(7);
                    EventScript_SetPendingSceneRequest((u16)(r5 | 0x8000));
                }
                break;
            case 3: case 4: case 5: case 6: case 8: case 9: case 10:
                MapCursor_SetSuspended(1);
                EventScript_SetSceneTransitionState(6);
                EventScript_SetPendingSceneRequest(r5);
                break;
            default:
                break;
            }
        }
    }
    s->st = 0;
    }
    }
}
