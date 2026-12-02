#include "event_script_context.h"
#include "event_script_task.h"
#include "types.h"

extern s32 EventScript_FindThreadSlot(s32);

TaskRecord *EventScript_Fork(struct EventScriptContext *parentContext, s32 relativeOffset, u8 threadId)
{
    EventScriptContext *parent = parentContext;
    s32 slotIndex;
    TaskRecord *task;
    u16 taskId;
    EventScriptContext *context;
    slotIndex = EventScript_FindThreadSlot(threadId);
    if (slotIndex < 0) return 0;
    taskId = slotIndex + 0x84;
    task = EventScript_CreateTask(sizeof(EventScriptContext), EventScript_UpdateTask, taskId, 0);
    context = task->context;
    EventScript_AttachThread(slotIndex, task);
    context->threadId = threadId;
    context->state = 1;
    context->programBase = parent->programBase;
    context->commandOffset = parent->commandOffset + relativeOffset;
    return task;
}
