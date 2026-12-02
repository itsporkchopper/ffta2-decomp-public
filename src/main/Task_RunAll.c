#include "task_scheduler.h"

extern void Mem_Free(TaskRecord *ptr);

#pragma opt_lifetimes off
void Task_RunAll(void)
{
    TaskResumeContext schedulerContext;
    TaskRecord *next;
    TaskRecord *prev;
    s32 shouldRun;
    TaskRecord *task;
    task = gTaskListHead;
    goto c1;
b1:
    shouldRun = 1;
    if (task->taskState != 0) shouldRun = 0;
    if (task->pause != 0) shouldRun = 0;
    if (shouldRun == 0) goto nx;
    switch (task->type) {
    case 0:
        gCurrentTask = task;
        task->directEntryPoint(task);
        break;
    case 1: {
        StackfulTaskRecord *stackfulTask = (StackfulTaskRecord *)task;
        stackfulTask->resumeDelayFrames--;
        if (stackfulTask->resumeDelayFrames > 0) break;
        gCurrentTask = task;
        if (stackfulTask->preResumeCallback != 0) stackfulTask->preResumeCallback(task);
        stackfulTask->resumeDelayFrames = Task_SwitchResumeContext(&schedulerContext, &stackfulTask->resumeContext);
        if (stackfulTask->resumeDelayFrames <= 0) task->taskState = 1;
        if (stackfulTask->postResumeCallback != 0) stackfulTask->postResumeCallback(task);
        break;
    }
    }
nx:
    task = task->next;
c1:
    if (task != 0) goto b1;
    prev = 0;
    task = gTaskListHead;
    gCurrentTask = 0;
    goto c2;
b2:
    if (task->taskState == 1) {
        if (task == gTaskListHead) {
            next = task->next;
            prev = 0;
            gTaskListHead = next;
        } else {
            prev->next = task->next;
            next = task->next;
        }
        Mem_Free(task);
    } else {
        next = task->next;
        prev = task;
    }
    task = next;
c2:
    if (task != 0) goto b2;
}
