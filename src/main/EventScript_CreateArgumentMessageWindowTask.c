#include "event_script_context.h"
#include "types.h"
#include "event_script_task.h"
extern void EventScript_UpdateArgumentMessageWindowTask(TaskRecord *task);
TaskRecord *EventScript_CreateArgumentMessageWindowTask(struct EventScriptContext *eventContext, u8 *command)
{
    TaskRecord *task = EventScript_CreateTask(0x18, EventScript_UpdateArgumentMessageWindowTask, eventContext->task->id, eventContext);
    EventScriptTaskContext *messageContext = task->context;
    messageContext->state = 0;
    messageContext->argumentMessageWindow.argumentMessageMode = command[2];
    messageContext->argumentMessageWindow.primaryArgument = command[3] | (command[4] << 8);
    messageContext->argumentMessageWindow.secondaryArgument = command[5];
    return task;
}
