#include "event_script_context.h"
#include "types.h"
#include "event_script_task.h"

extern EventScriptTaskContext *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);

TaskRecord *EventScript_CreateTask(s32 contextSize, TaskCallback entryPoint, s16 taskId, struct EventScriptContext *parentContext)
{
    TaskRecord *task;
    EventScriptTaskContext *context;
    s32 fromFront;
    s32 contextByteCount;
    task = Task_Create(2, (u32)entryPoint, 0, taskId);
    contextByteCount = contextSize;
    fromFront = contextSize < 0 ? 0 : (contextByteCount = contextSize, 1);
    context = Mem_AllocFromHeap(2, contextByteCount >= 0 ? contextByteCount : -contextByteCount, 2, fromFront);
    MI_CpuFill8(context, 0, contextByteCount);
    task->context = context;
    context->task = task;
    context->parentContext = parentContext;
    if (parentContext != 0) {
        parentContext->childFinished = 0;
        parentContext->childTask = context->task;
    }
    return task;
}
