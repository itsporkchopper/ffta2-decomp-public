#include "task_scheduler.h"

void Task_ReplaceFunctionAndRestart(TaskRecord *task, u32 entryPoint)
{
    StackfulTaskRecord *stackfulTask;
    if (task->type == 0) {
        task->directEntryPoint = (TaskCallback)entryPoint;
        task->taskState = 0;
        task->unk_06 = 0;
        task->context = 0;
        task->pause = 0;
        return;
    }
    stackfulTask = (StackfulTaskRecord *)task;
    stackfulTask->resumeDelayFrames = 1;
    task->directEntryPoint = 0;
    stackfulTask->resumeContext.r4 = entryPoint;
    stackfulTask->resumeContext.r5 = (u32)task;
    stackfulTask->resumeContext.stackPointer = (u32)(stackfulTask + 1) + stackfulTask->stackByteCount;
    Task_InitializeResumeContext(&stackfulTask->resumeContext);
    task->taskState = 0;
    task->unk_06 = 0;
    task->context = 0;
    task->pause = 0;
    if (gCurrentTask == task) {
        Task_ReturnToSchedulerForRestart();
    }
}
