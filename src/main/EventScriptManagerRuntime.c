#include "event_script_context.h"
#include "event_script_runtime_state.h"
#include "event_script_task.h"

typedef struct {
    u8 reserved00[8];
    s32 phase;
} EventScriptQueueTask;

typedef struct {
    TaskRecord *primaryTask;
    TaskRecord *threadTasks[12];
    EventPathPoint pathBuffers[17][16];
    u32 pathBuildActivityMask;
    u32 effectSignaledUnit;
    u16 originSceneId;
    u8 effectLoadRequestAccepted;
    u8 selectionCount;
    u8 selectionValues[24];
    u8 lastWindowChoiceIndex;
    u8 normalSpriteAnimationStepOverride;
    u8 reserved49a[2];
} EventScriptManager;

typedef struct {
    EventScriptManager *manager;
    TaskRecord *queueTask;
} EventScriptManagerControl;

EventScriptManagerControl gEventScriptManagerControl;

extern void EventScript_ResetThreadSlots(void);
extern void EventScript_SetOriginSceneId(u16 sceneId);
extern u16 Scene_GetCurrentId(void);
extern void EventScript_KillThreads(void);
extern u32 EventScript_GetOriginSceneId(void);
extern u32 Mem_AllocFromHeap(u32 heapId, s32 size, u32 unusedParameter, s32 fromFront);
extern void Mem_Free(u32 address);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);

void EventScript_InitManager(void)
{
    if (gEventScriptManagerControl.manager != 0) return;
    gEventScriptManagerControl.manager = (EventScriptManager *)Mem_AllocFromHeap(2, 0x49c, 2, 1);
    MI_CpuFill8(gEventScriptManagerControl.manager, 0, 0x49c);
    EventScript_ResetThreadSlots();
    EventScript_SetOriginSceneId(Scene_GetCurrentId());
}

void EventScript_ReleaseManager(void)
{
    if (gEventScriptManagerControl.manager == 0) return;
    EventScript_KillThreads();
    Mem_Free((u32)gEventScriptManagerControl.manager);
    gEventScriptManagerControl.manager = 0;
}

extern void EventScript_ResetSceneLocalVariablesAndFlags();
extern void EventScript_ClearQueue();
extern void EventScript_Enqueue(s32);
extern void EventScript_ReleaseResourcesAndResetSelection(s32);
extern void EventScript_SetSavedEventFileIndexThunk(s32);
extern void EventScript_LoadResourcesFromSavedSelection(s32);
void EventScript_ReloadResourcesForProgramZero(void)
{
    EventScript_ResetSceneLocalVariablesAndFlags();
    EventScript_ClearQueue();
    EventScript_Enqueue(0);
    EventScript_ReleaseResourcesAndResetSelection(0);
    EventScript_SetSavedEventFileIndexThunk(0x27);
    EventScript_LoadResourcesFromSavedSelection(0);
}

extern void MapCursor_SetSuspended(s32);
extern s32 EventScript_PeekQueuedScript();
extern void EventScript_ResetQueueState();
extern void EventScript_PopQueuedScript();
extern s32 EventScript_TryChangeSceneModeFourteenToNine();
extern void EventScript_RestartQueueFromSavedSelection();
extern s32 EventScript_GetQueueCount();
extern s32 EventScript_GetSceneActionMode();
extern void EventScript_RequestQueueStart();
extern void EventScript_SetSceneMode(s32);
extern void EventScript_SetPendingSceneRequest(u32);
extern void EventScript_SetSceneTransitionState(s32);
extern s32 EventScript_GetTransitionResourceEntryId();

void EventScript_UpdateQueueTask(TaskRecord *schedulerTask)
{
    EventScriptQueueTask *task = (EventScriptQueueTask *)schedulerTask;
    u32 originSceneId;
    s32 processQueueExit;
    switch (task->phase) {
    case 0:
        if (gEventScriptState.queuePhase != 1) return;
        MapCursor_SetSuspended(1);
        gEventScriptState.queuePhase = 2;
        task->phase = 1;
        if (EventScript_PeekQueuedScript() != -1) return;
        EventScript_ReloadResourcesForProgramZero();
        return;
    case 1:
        EventScript_InitManager();
        gEventScriptManagerControl.manager->primaryTask = EventScript_Start((u16)EventScript_PeekQueuedScript());
        gEventScriptState.queuePhase = 3;
        task->phase = 3;
        return;
    case 2:
        break;
    case 3:
        if (gEventScriptManagerControl.manager->primaryTask != 0) return;
        task->phase = 4;
        gEventScriptState.queuePhase = 4;
        return;
    case 4:
        task->phase = 5;
        return;
    case 5:
    {
    originSceneId = EventScript_GetOriginSceneId();
    processQueueExit = 0;
    EventScript_ResetQueueState();
    EventScript_ReleaseManager();
    EventScript_PopQueuedScript();
    if (EventScript_TryChangeSceneModeFourteenToNine() != 0) {
        EventScript_RestartQueueFromSavedSelection();
        task->phase = 0;
        return;
    }
    if (EventScript_GetQueueCount() != 0) {
        if (Scene_GetCurrentId() == 4) {
            if (EventScript_GetSceneActionMode() != 4) {
                processQueueExit = 1;
            } else {
                EventScript_RequestQueueStart();
                EventScript_SetSceneMode(9);
            }
        } else {
            switch (originSceneId) {
            default:
                EventScript_ClearQueue();
                processQueueExit = 1;
                break;
            case 2:
            case 7:
                EventScript_RequestQueueStart();
                EventScript_SetSceneMode(9);
                break;
            }
        }
    } else {
        processQueueExit = 1;
    }
    if (processQueueExit != 0) {
        if (Scene_GetCurrentId() == 4) {
            if (EventScript_GetSceneActionMode() == 4) EventScript_ReleaseResourcesAndResetSelection(1);
        } else {
            switch (originSceneId) {
            case 2:
                EventScript_SetPendingSceneRequest(originSceneId);
                MapCursor_SetSuspended(0);
                if (EventScript_GetTransitionResourceEntryId() != 0) {
                    MapCursor_SetSuspended(1);
                    EventScript_SetSceneTransitionState(7);
                    EventScript_SetPendingSceneRequest((u16)(originSceneId | 0x8000));
                }
                break;
            case 3: case 4: case 5: case 6: case 8: case 9: case 10:
                MapCursor_SetSuspended(1);
                EventScript_SetSceneTransitionState(6);
                EventScript_SetPendingSceneRequest(originSceneId);
                break;
            default:
                break;
            }
        }
    }
    task->phase = 0;
    }
    }
}

void EventScript_CreateQueueTask(void)
{
    gEventScriptManagerControl.queueTask = Task_Create(2, (u32)EventScript_UpdateQueueTask, 0, 0x82);
}

extern void Task_KillById(s32);
void EventScript_DestroyQueueTask(void)
{
    Task_KillById(0x82);
    gEventScriptManagerControl.queueTask = 0;
}

u32 EventScript_GetOriginSceneId(void)
{
    if (gEventScriptManagerControl.manager != 0) return gEventScriptManagerControl.manager->originSceneId;
    return 0;
}

void EventScript_SetOriginSceneId(u16 sceneId)
{
    if (gEventScriptManagerControl.manager != 0) gEventScriptManagerControl.manager->originSceneId = sceneId;
}

void EventScript_ResetThreadSlots(void)
{
    s32 threadSlotIndex;
    if (gEventScriptManagerControl.manager == 0) return;
    threadSlotIndex = 0;
    goto cond;
body:
    gEventScriptManagerControl.manager->threadTasks[threadSlotIndex] = (TaskRecord *)-1;
    threadSlotIndex++;
cond:
    if (threadSlotIndex < 12) goto body;
}

#pragma opt_loop_invariants off
s32 EventScript_FindThreadSlot(s32 threadId)
{
    s32 threadSlotIndex;
    threadSlotIndex = 0;
    goto cond;
body:
    {
        TaskRecord *slotTask = gEventScriptManagerControl.manager->threadTasks[threadSlotIndex];
        EventScriptContext *context;
        if ((s32)slotTask == -1) {
            goto found;
        }
        context = slotTask->context;
        if (threadId == 0x80) goto next;
        if (context->threadId != threadId) goto next;
        return -1;
    }
found:
    return threadSlotIndex;
next:
    threadSlotIndex++;
cond:
    if (threadSlotIndex < 12) goto body;
    return -1;
}
#pragma opt_loop_invariants reset

void EventScript_AttachThread(s32 threadSlotIndex, TaskRecord *threadTask)
{
    if (gEventScriptManagerControl.manager->threadTasks[threadSlotIndex] == (TaskRecord *)-1) gEventScriptManagerControl.manager->threadTasks[threadSlotIndex] = threadTask;
}

void EventScript_DetachThread(TaskRecord *threadTask)
{
    s32 threadSlotIndex;
    EventScriptManager *manager = gEventScriptManagerControl.manager;
    if (manager == 0) return;
    threadSlotIndex = 0;
    goto cond;
body:
    {
        TaskRecord *slotTask = manager->threadTasks[threadSlotIndex];
        if (slotTask != (TaskRecord *)-1) {
            if (slotTask == threadTask) {
                manager->threadTasks[threadSlotIndex] = (TaskRecord *)-1;
                return;
            }
        }
    }
    threadSlotIndex++;
cond:
    if (threadSlotIndex < 12) goto body;
}

#pragma opt_loop_invariants off
BOOL EventScript_IsThreadRunning(s32 threadId)
{
    EventScriptManager *threadManager;
    s32 threadSlotIndex;
    threadSlotIndex = 0;
    goto cond;
body:
    threadManager = gEventScriptManagerControl.manager;
    {
        TaskRecord *slotTask = threadManager->threadTasks[threadSlotIndex];
        if ((s32)slotTask != -1) {
            if (threadId == 0xff) return 1;
            if (((EventScriptContext *)slotTask->context)->threadId == threadId) return 1;
        }
    }
    threadSlotIndex++;
cond:
    if (threadSlotIndex < 12) goto body;
    return 0;
}
#pragma opt_loop_invariants reset

extern void EventScript_NoopTaskIndexCleanup(u8);
extern void EventScript_ClearTaskIndexRecord(u8);
void EventScript_DestroyTask(TaskRecord *threadTask)
{
    EventScriptContext *context;
    if (threadTask == (TaskRecord *)-1) return;
    context = threadTask->context;
    EventScript_NoopTaskIndexCleanup(context->taskIndex);
    EventScript_ClearTaskIndexRecord(context->taskIndex);
    if (context->ownsProgramBuffer != 0) {
        Mem_Free((u32)context->programBase);
        context->ownsProgramBuffer = 0;
    }
    if (threadTask == gEventScriptManagerControl.manager->primaryTask) gEventScriptManagerControl.manager->primaryTask = 0;
    Mem_Free((u32)context);
    threadTask->context = 0;
    Task_Kill(threadTask);
}

void EventScript_KillThreads(void)
{
    s32 threadSlotIndex = 0;
    goto cond;
body:
    EventScript_DestroyTask(gEventScriptManagerControl.manager->threadTasks[threadSlotIndex]);
    gEventScriptManagerControl.manager->threadTasks[threadSlotIndex] = (TaskRecord *)-1;
    threadSlotIndex++;
cond:
    if (threadSlotIndex < 12) goto body;
}

EventPathPoint *EventPath_GetBuffer(s32 pathIndex)
{
    EventScriptManager *manager = gEventScriptManagerControl.manager;
    if (manager == 0) return 0;
    if (pathIndex < 0 || pathIndex > 0x10) return 0;
    return manager->pathBuffers[pathIndex];
}

void EventPath_MarkBuildActivity(s32 pathIndex)
{
    EventScriptManager *eventScriptManager = gEventScriptManagerControl.manager;
    if (eventScriptManager == 0) return;
    if (pathIndex < 0) return;
    if (pathIndex > 0x10) return;
    eventScriptManager->pathBuildActivityMask |= 1 << pathIndex;
}

void EventScript_SetEffectLoadRequestAccepted(u8 requestAccepted)
{
    if (gEventScriptManagerControl.manager != 0) gEventScriptManagerControl.manager->effectLoadRequestAccepted = requestAccepted;
}

u8 EventScript_IsEffectLoadRequestAccepted(void)
{
    if (gEventScriptManagerControl.manager != 0) return gEventScriptManagerControl.manager->effectLoadRequestAccepted;
    return 0;
}

void EventScript_SetSelectionCount(u8 selectionCount)
{
    if (gEventScriptManagerControl.manager != 0) gEventScriptManagerControl.manager->selectionCount = selectionCount;
}

u8 EventScript_GetSelectionCount(void)
{
    if (gEventScriptManagerControl.manager != 0) return gEventScriptManagerControl.manager->selectionCount;
    return 0;
}

void EventScript_ClearSelectionValues(void)
{
    if (gEventScriptManagerControl.manager == 0) return;
    MI_CpuFill8(gEventScriptManagerControl.manager->selectionValues, 0, 0x18);
}

void EventScript_SetSelectionValue(u32 selectionIndex, u8 selectionValue)
{
    EventScriptManager *eventScriptManager = gEventScriptManagerControl.manager;
    if (selectionIndex >= 0x18) selectionIndex = 0x17;
    if (eventScriptManager != 0) eventScriptManager->selectionValues[selectionIndex] = selectionValue;
}

u8 EventScript_GetSelectionValue(u32 selectionIndex)
{
    EventScriptManager *eventScriptManager = gEventScriptManagerControl.manager;
    if (selectionIndex >= 0x18) selectionIndex = 0x17;
    if (eventScriptManager != 0) return eventScriptManager->selectionValues[selectionIndex];
    return 0;
}

void EventScript_SetLastWindowChoiceIndex(u32 choiceIndex)
{
    if (gEventScriptManagerControl.manager != 0) gEventScriptManagerControl.manager->lastWindowChoiceIndex = (u8)choiceIndex;
}

u8 EventScript_GetLastWindowChoiceIndex(void)
{
    if (gEventScriptManagerControl.manager != 0) return gEventScriptManagerControl.manager->lastWindowChoiceIndex;
    return 0;
}

void EventScript_SetNormalSpriteAnimationStepOverride(u8 animationStepOverride)
{
    if (gEventScriptManagerControl.manager != 0) gEventScriptManagerControl.manager->normalSpriteAnimationStepOverride = animationStepOverride;
}

u8 EventScript_GetNormalSpriteAnimationStepOverride(void)
{
    if (gEventScriptManagerControl.manager != 0) return gEventScriptManagerControl.manager->normalSpriteAnimationStepOverride;
    return 0;
}

void EventScript_SetEffectSignaledUnit(u32 signaledUnit)
{
    if (gEventScriptManagerControl.manager != 0) gEventScriptManagerControl.manager->effectSignaledUnit = signaledUnit;
}

u32 EventScript_GetEffectSignaledUnit(void)
{
    if (gEventScriptManagerControl.manager != 0) return gEventScriptManagerControl.manager->effectSignaledUnit;
    return 0;
}
