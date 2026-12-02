#include "event_message_task.h"
#include "event_script_task.h"
#include "pad.h"

extern u32 Touch_GetFlags(void);
extern void NNS_SndSetMasterVolume(u32 volume);
extern void GXx_SetMasterBrightness_(s32 brightnessRegister, s32 brightness);
extern void EventScript_SetSceneMode(s32 sceneMode);
extern void Battle_StartWorkerPauseTask(void);
extern void EfxPool_RequestSharedResourceCleanup(void);
extern BOOL EventMessage_IsSegmentedTextPanelTaskAbsent(void);
extern s32 Battle_IsWorkerPauseTaskAbsent(void);
extern s32 EfxPool_PollSharedResourceCleanup(void);
void EventScript_UpdateInputFadeOutTask(TaskRecord *task)
{
    EventScriptInputFadeOutTaskContext *fadeOutContext = task->context;
    s32 pressedKeys;
    if (fadeOutContext == 0) return;
    switch (fadeOutContext->state) {
    case 0:
        pressedKeys = Pad_GetPressed();
        if (Touch_GetFlags() & 2) pressedKeys = 1;
        if (pressedKeys & 3) fadeOutContext->state = 1;
        return;
    case 1:
        fadeOutContext->fadeLevel = 0x10;
        fadeOutContext->state = 2;
        return;
    case 2:
        NNS_SndSetMasterVolume(fadeOutContext->fadeLevel * 127 / 16);
        GXx_SetMasterBrightness_(0x0400006c, fadeOutContext->fadeLevel - 0x10);
        if (fadeOutContext->fadeLevel > 0) {
            fadeOutContext->fadeLevel--;
            return;
        }
        gEventMessageTaskState.segmentedTextPanelExitRequested = 1;
        if (gEventMessageTaskState.resourceCleanupSuppressed != 0) {
            EventScript_SetSceneMode(0);
            fadeOutContext->state = 4;
            return;
        }
        Battle_StartWorkerPauseTask();
        EfxPool_RequestSharedResourceCleanup();
        fadeOutContext->state = 3;
        return;
    case 3:
        if (EventMessage_IsSegmentedTextPanelTaskAbsent() == 0) return;
        if (Battle_IsWorkerPauseTaskAbsent() == 0) return;
        if (EfxPool_PollSharedResourceCleanup() == 0) return;
        EventScript_SetSceneMode(0);
        fadeOutContext->state = 4;
        return;
    case 4:
        break;
    case 5:
        EventScript_FinalizeTaskContext(task);
        Task_Kill(task);
        gEventMessageTaskState.inputFadeOutTask = 0;
        return;
    }
}
