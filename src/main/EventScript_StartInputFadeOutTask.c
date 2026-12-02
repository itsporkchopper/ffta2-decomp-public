#include "event_message_task.h"
#include "event_script_task.h"
#include "types.h"
extern void EventScript_UpdateInputFadeOutTask(TaskRecord *task);
void EventScript_StartInputFadeOutTask(void)
{
    TaskRecord *task;
    EventScriptInputFadeOutTaskContext *fadeOutContext;
    if (gEventMessageTaskState.inputFadeOutTask != 0) return;
    task = EventScript_CreateTask(sizeof(EventScriptInputFadeOutTaskContext), EventScript_UpdateInputFadeOutTask, 0x84, 0);
    gEventMessageTaskState.inputFadeOutTask = task;
    fadeOutContext = task->context;
    gEventMessageTaskState.segmentedTextPanelExitRequested = 0;
    gEventMessageTaskState.resourceCleanupSuppressed = 1;
    fadeOutContext->state = 0;
}
