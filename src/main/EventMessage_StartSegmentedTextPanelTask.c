#include "event_message_task.h"
#include "event_script_task.h"
#include "types.h"
extern void EventMessage_UpdateSegmentedTextPanelTask(TaskRecord *task);
void EventMessage_StartSegmentedTextPanelTask(u8 effectSelector)
{
    EventMessageSegmentedPanelContext *context;
    TaskRecord *task;
    if (gEventMessageTaskState.segmentedPanelTask != 0) return;
    task = EventScript_CreateTask(sizeof(EventMessageSegmentedPanelContext), EventMessage_UpdateSegmentedTextPanelTask, 0x84, 0);
    gEventMessageTaskState.segmentedPanelTask = task;
    context = task->context;
    context->state = 0;
    context->effectSelector = effectSelector;
    context->elapsedTicks = 0;
}
