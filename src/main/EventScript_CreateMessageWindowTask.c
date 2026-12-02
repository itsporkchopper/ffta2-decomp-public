#include "event_script_context.h"
#include "types.h"
#include "event_script_task.h"
extern void EventScript_UpdateMessageWindowTask(TaskRecord *task);
TaskRecord *EventScript_CreateMessageWindowTask(struct EventScriptContext *eventContext, u8 *command)
{
    TaskRecord *task = EventScript_CreateTask(0x1c, EventScript_UpdateMessageWindowTask, eventContext->task->id, eventContext);
    EventScriptTaskContext *messageWindowContext = task->context;
    messageWindowContext->state = 0;
    messageWindowContext->messageWindow.messageIndex = command[2] | (command[3] << 8);
    messageWindowContext->messageWindow.unk_12 = command[4] & 3;
    messageWindowContext->messageWindow.choiceCancellationDisabled = (command[4] >> 3) & 1;
    messageWindowContext->messageWindow.scaleTransitionEnabled = (command[4] >> 4) & 1;
    messageWindowContext->messageWindow.textCentered = (command[4] >> 5) & 1;
    messageWindowContext->messageWindow.useFramedStyle = (command[4] >> 6) & 1;
    messageWindowContext->messageWindow.textAdvanceInputSuppressed = (command[4] >> 7) & 1;
    messageWindowContext->messageWindow.titleSelectorCode = 0;
    messageWindowContext->messageWindow.yPlacementOffset = command[6];
    return task;
}
