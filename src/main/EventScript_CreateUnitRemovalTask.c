#include "event_script_context.h"
#include "types.h"
#include "event_script_task.h"
extern u32 Unit_ResolveSelector(u32 selector);
extern u8 Unit_GetDirection(u32 unit);
extern void EventScript_UpdateUnitRemovalTask(TaskRecord *task);
TaskRecord *EventScript_CreateUnitRemovalTask(struct EventScriptContext *eventContext, u8 *command)
{
    TaskRecord *task = EventScript_CreateTask(0x50, EventScript_UpdateUnitRemovalTask, eventContext->task->id, eventContext);
    EventScriptTaskContext *removalContext = task->context;
    u32 unit = Unit_ResolveSelector(command[2]);
    removalContext->unit = unit;
    removalContext->state = 0;
    removalContext->unitRemoval.direction = command[3];
    removalContext->unitRemoval.queuedAnimationUnit = 0;
    removalContext->unitRemoval.moveDistance = command[4];
    removalContext->unitRemoval.useTransitionEfx = 0;
    if (removalContext->unitRemoval.direction == 0x1f) {
        removalContext->unitRemoval.direction = Unit_GetDirection(unit);
    } else if (removalContext->unitRemoval.direction == 0x20) {
        removalContext->unitRemoval.useTransitionEfx = 1;
        removalContext->unitRemoval.direction = Unit_GetDirection(unit);
    }
    return task;
}
