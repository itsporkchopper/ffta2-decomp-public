#include "event_script_context.h"
#include "types.h"
#include "event_script_task.h"
extern void EventScript_UpdateEffectPositionOffsetTask(TaskRecord *task);
TaskRecord *EventScript_CreateEffectPositionOffsetTask(struct EventScriptContext *eventContext, u8 *command)
{
    TaskRecord *task = EventScript_CreateTask(0x60, EventScript_UpdateEffectPositionOffsetTask, eventContext->task->id, eventContext);
    EventScriptTaskContext *offsetContext = task->context;
    offsetContext->state = 0;
    offsetContext->effectPositionOffset.deltaX = command[2] | (command[3] << 8);
    offsetContext->effectPositionOffset.deltaY = command[4] | (command[5] << 8);
    offsetContext->effectPositionOffset.deltaZ = command[6] | (command[7] << 8);
    offsetContext->effectPositionOffset.stepCount = command[8] | (command[9] << 8);
    return task;
}
