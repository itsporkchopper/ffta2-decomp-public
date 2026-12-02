#include "event_script_context.h"
#include "types.h"
#include "event_script_task.h"
extern void EventScript_UpdateArgumentMessageWindowTask(TaskRecord *task);
TaskRecord *EventScript_CreateCustomArgumentMessageWindowTask(struct EventScriptContext *eventContext, u8 *command)
{
    TaskRecord *task = EventScript_CreateTask(0x18, EventScript_UpdateArgumentMessageWindowTask, eventContext->task->id, eventContext);
    EventScriptTaskContext *messageContext = task->context;
    messageContext->state = 0;
    messageContext->argumentMessageWindow.argumentMessageMode = 0x400;
    messageContext->argumentMessageWindow.primaryArgument = command[2] | (command[3] << 8);
    messageContext->argumentMessageWindow.secondaryArgument = command[6];
    messageContext->argumentMessageWindow.customEventMessageIndex = command[4] | (command[5] << 8);
    return task;
}
