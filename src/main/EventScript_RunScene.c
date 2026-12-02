#include "types.h"

typedef struct { u8 pad[8]; s32 state; } EventSceneTaskView;
extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(s32);
extern s32 EventAudio_IsStreamActive(void);
extern void EventScript_InitializeSceneResources(void);
extern void EventScript_CreateQueueTask(s32);
extern void EventScript_SetSceneTransitionState(s32);
extern s32 Scene_PollSharedResourceLoads(void);
extern void EventScript_StartSceneQueue(void);
extern s32 EventScript_ProcessSceneTransition(void);
extern s32 MenuGraphics_PollShutdownAfterFade(void);
extern void EventScript_ReleaseSceneResources(void);
extern void EventScript_DestroyQueueTask(void);
extern u16 EventScript_GetPendingSceneRequest(void);
extern void Scene_RequestChange(u16);
extern void MenuGraphics_SetSceneTaskIndex(s32);

void EventScript_RunScene(EventSceneTaskView *task)
{
    switch (task->state) {
    case 0:
        if (FileEntry_AreAllDone() == 0) return;
        if (EventAudio_IsStreamActive() == 0) {
            FileEntry_SetReadChunkSize(0x40000);
        } else {
            FileEntry_SetReadChunkSize(0x800);
        }
        EventScript_InitializeSceneResources();
        EventScript_CreateQueueTask(0x82);
        EventScript_SetSceneTransitionState(0);
        task->state = 1;
        return;
    case 1:
        if (Scene_PollSharedResourceLoads() == 0) return;
        EventScript_StartSceneQueue();
        task->state = 2;
        return;
    case 2:
        task->state = EventScript_ProcessSceneTransition();
        return;
    case 3:
        if (MenuGraphics_PollShutdownAfterFade() != 0) task->state = 4;
        return;
    case 4:
        EventScript_ReleaseSceneResources();
        EventScript_DestroyQueueTask();
        task->state = 5;
        return;
    case 5: {
        u32 pendingSceneRequest = EventScript_GetPendingSceneRequest();
        Scene_RequestChange(pendingSceneRequest & 0x7fff);
        if (pendingSceneRequest & 0x8000) MenuGraphics_SetSceneTaskIndex(0x14);
        task->state = 6;
        return;
    }
    case 6:
        return;
    }
}
