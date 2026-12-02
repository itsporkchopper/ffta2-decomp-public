#include "event_message_task.h"
#include "types.h"
BOOL EventScript_TryRequestInputFadeOutTaskExit(void)
{
    if (gEventMessageTaskState.inputFadeOutTask != 0) {
        EventScriptInputFadeOutTaskContext *fadeOutContext = gEventMessageTaskState.inputFadeOutTask->context;
        if (fadeOutContext->state == 4) {
            fadeOutContext->state = 5;
            return 1;
        }
    }
    return 0;
}
