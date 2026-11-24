#include "types.h"

typedef struct { u32 f0; u32 f4; u32 childTask; u8 childFinished; } CB;
typedef struct { CB *parentContext; void *task; } P;
typedef struct { u32 f0; u32 f4; void *context; } S;

extern S *Task_Create(s32, s32, s32, s32);
extern P *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);

S *EventScript_CreateTask(s32 contextSize, s32 entryPoint, s32 taskId, CB *parentContext)
{
    S *task;
    P *context;
    s32 fl;
    s32 m;
    task = Task_Create(2, entryPoint, 0, taskId);
    m = contextSize;
    fl = contextSize < 0 ? 0 : (m = contextSize, 1);
    context = Mem_AllocFromHeap(2, m >= 0 ? m : -m, 2, fl);
    MI_CpuFill8(context, 0, m);
    task->context = context;
    context->task = task;
    context->parentContext = parentContext;
    if (parentContext != 0) {
        parentContext->childFinished = 0;
        parentContext->childTask = (u32)context->task;
    }
    return task;
}
