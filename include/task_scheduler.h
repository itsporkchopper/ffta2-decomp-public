#ifndef FFTA2_TASK_SCHEDULER_H
#define FFTA2_TASK_SCHEDULER_H

#include "task.h"

typedef struct {
    u32 r4;
    u32 r5;
    u32 r6ThroughR11[6];
    u32 stackPointer;
    u32 linkRegister;
} TaskResumeContext;
SYSTEM_DATA_ASSERT_SIZE(TaskResumeContext, 0x28);

typedef struct {
    TaskRecord task;
    TaskResumeContext resumeContext;
    TaskCallback preResumeCallback;
    TaskCallback postResumeCallback;
    s32 resumeDelayFrames;
    s32 stackByteCount;
} StackfulTaskRecord;
SYSTEM_DATA_ASSERT_SIZE(StackfulTaskRecord, 0x54);

typedef struct {
    u16 timeoutFrames;
    u16 buttonMask;
    void *hitRects;
    TaskRecord *waitingTask;
} TaskInputWaitState;
SYSTEM_DATA_ASSERT_SIZE(TaskInputWaitState, 0xc);

extern TaskRecord *gTaskListHead;
extern TaskRecord *gCurrentTask;

void Task_InitializeResumeContext(TaskResumeContext *context);
s32 Task_SwitchResumeContext(TaskResumeContext *schedulerContext, TaskResumeContext *taskContext);
void Task_NoopCallback(s32 delayFrames);
void Task_SaveContextAndYieldToScheduler(s32 delayFrames);
void Task_ReturnToSchedulerForRestart(void);
void Task_ResumeAfterInputOrTimeout(TaskRecord *task);

#endif
