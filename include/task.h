#ifndef FFTA2_TASK_H
#define FFTA2_TASK_H

#include "assert_size.h"
#include "types.h"

typedef struct TaskRecord TaskRecord;
typedef void (*TaskCallback)(TaskRecord *task);

struct TaskRecord {
    s16 id;
    s8 taskState;
    s8 type;
    s8 pause;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    void *context;
    void (*yieldCallback)(s32 delayFrames);
    TaskCallback directEntryPoint;
    TaskRecord *next;
    TaskRecord *creatorTask;
};
SYSTEM_DATA_ASSERT_SIZE(TaskRecord, 0x1c);

TaskRecord *Task_Create(u32 heapId, u32 entryPoint, s32 stackByteCount, s16 taskId);
void Task_Kill(TaskRecord *task);
void Task_Pause(TaskRecord *task);
void Task_Resume(TaskRecord *task);

void Task_WaitForInputOrTimeout(TaskRecord *task, u16 timeoutFrames, u16 buttonMask, s16 inputWaitTaskId, void *hitRects);

void Task_SetPreCallback(TaskRecord *task, TaskCallback callback);
void Task_SetPostCallback(TaskRecord *task, TaskCallback callback);
void Task_ReplaceFunctionAndRestart(TaskRecord *task, u32 entryPoint);

#endif
