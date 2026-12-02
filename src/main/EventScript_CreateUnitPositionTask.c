#include "event_script_context.h"
#include "types.h"
#include "event_script_task.h"
extern u32 Unit_ResolveSelector(u32 selector);
extern void EventScript_UpdateUnitPositionTask(TaskRecord *task);
TaskRecord *EventScript_CreateUnitPositionTask(struct EventScriptContext *eventContext, u8 *command)
{
    TaskRecord *task = EventScript_CreateTask(0x60, EventScript_UpdateUnitPositionTask, eventContext->task->id, eventContext);
    EventScriptTaskContext *positionContext = task->context;
    positionContext->unit = Unit_ResolveSelector(command[2]);
    positionContext->state = 0;
    positionContext->unitPosition.deltaX = command[3] | (command[4] << 8);
    positionContext->unitPosition.deltaY = command[5] | (command[6] << 8);
    positionContext->unitPosition.deltaZ = command[7] | (command[8] << 8);
    positionContext->unitPosition.stepCountFromDistance = command[9];
    positionContext->unitPosition.stepCountOrStepDistance = command[10] | (command[11] << 8);
    return task;
}
