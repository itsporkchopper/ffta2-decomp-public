#include "event_message_task.h"
#include "types.h"
BOOL EventScript_TryMarkInputFadeOutTaskExitReady(void)
{
    if (gEventMessageTaskState.inputFadeOutTask == 0) return 0;
    ((EventScriptInputFadeOutTaskContext *)gEventMessageTaskState.inputFadeOutTask->context)->state = 4;
    return 1;
}
