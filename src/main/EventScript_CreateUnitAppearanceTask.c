#include "event_script_context.h"
#include "types.h"
#include "event_script_task.h"
extern void EventScript_UpdateUnitAppearanceTask(TaskRecord *task);
TaskRecord *EventScript_CreateUnitAppearanceTask(struct EventScriptContext *eventContext, u32 unit, u8 appearanceKind, u8 requestedStartValue, u8 endValue, u8 stepCount)
{
    TaskRecord *task = EventScript_CreateTask(0x2c, EventScript_UpdateUnitAppearanceTask, eventContext->task->id, eventContext);
    EventScriptTaskContext *appearanceContext = task->context;
    appearanceContext->unit = unit;
    appearanceContext->state = 0;
    appearanceContext->unitAppearance.appearanceKind = appearanceKind;
    appearanceContext->unitAppearance.requestedStartValue = requestedStartValue;
    appearanceContext->unitAppearance.endValue = endValue;
    appearanceContext->unitAppearance.stepCount = stepCount;
    return task;
}
