#include "types.h"

typedef struct T {
    s16 id; s8 taskState; s8 type; s8 pause; u8 f5; u8 f6; u8 pad7;
    u32 context; u32 fc; u32 directEntryPoint; u32 f14; u32 f18; u32 contextR4; u32 contextR5;
    u8 pad24[0x18]; u32 contextStackPointer; u8 pad40[0xc]; s32 resumeDelayFrames; s32 stackByteCount; u32 f54;
} T;
extern T *gCurrentTask;
extern void Task_InitializeResumeContext(void *resumeContext);
extern void Task_ReturnToSchedulerForRestart(void);

void Task_ReplaceFunctionAndRestart(T *task, u32 entryPoint)
{
    if (task->type == 0) {
        task->directEntryPoint = entryPoint;
        task->taskState = 0;
        task->f6 = 0;
        task->context = 0;
        task->pause = 0;
        return;
    }
    task->resumeDelayFrames = 1;
    task->directEntryPoint = 0;
    task->contextR4 = entryPoint;
    task->contextR5 = (u32)task;
    task->contextStackPointer = (u32)((u8 *)task + 0x54) + task->stackByteCount;
    Task_InitializeResumeContext((u8 *)task + 0x1c);
    task->taskState = 0;
    task->f6 = 0;
    task->context = 0;
    task->pause = 0;
    if (gCurrentTask == task) {
        Task_ReturnToSchedulerForRestart();
    }
}
