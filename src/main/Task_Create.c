#include "task_scheduler.h"

extern TaskRecord *Mem_AllocFromHeap(u32 heapId, s32 byteCount, u32 unusedParameter, s32 fromFront);

#pragma opt_propagation off
TaskRecord *Task_Create(u32 heapId, u32 entryPoint, s32 stackByteCount, s16 taskId)
{
    TaskRecord *task;
    TaskRecord *listHead;
    TaskRecord *insertionCursor;
    TaskRecord *nextTask;
    s32 allocationByteCount;
    s32 allocateFromFront;
    if (stackByteCount <= 0) {
        allocateFromFront = 0;
        allocationByteCount = (s32)((u8 *)allocateFromFront + 0x1c - (u8 *)0);
        allocationByteCount = (allocationByteCount + 0x1f) & ~0x1f;
        if (allocationByteCount >= 0) allocateFromFront = 1;
        if (allocationByteCount < 0) allocationByteCount = -allocationByteCount;
        task = Mem_AllocFromHeap(heapId, allocationByteCount, 1, allocateFromFront);
        task->type = 0;
        task->yieldCallback = Task_NoopCallback;
        task->directEntryPoint = (TaskCallback)entryPoint;
    } else {
        StackfulTaskRecord *stackfulTask;
        allocationByteCount = (stackByteCount + 0x77) & ~0x1f;
        allocateFromFront = allocationByteCount < 0 ? 0 : (allocationByteCount = allocationByteCount, 1);
        if (allocationByteCount < 0) allocationByteCount = -allocationByteCount;
        task = Mem_AllocFromHeap(heapId, allocationByteCount, 1, allocateFromFront);
        stackfulTask = (StackfulTaskRecord *)task;
        task->type = 1;
        task->yieldCallback = Task_SaveContextAndYieldToScheduler;
        stackfulTask->resumeDelayFrames = 1;
        task->directEntryPoint = 0;
        stackfulTask->preResumeCallback = 0;
        stackfulTask->postResumeCallback = 0;
        stackfulTask->stackByteCount = stackByteCount;
        ((u32 *)(stackfulTask + 1))[0] = 0x12345678;
        ((u32 *)(stackfulTask + 1))[1] = 0x23456781;
        ((u32 *)(stackfulTask + 1))[2] = 0x34567812;
        ((u32 *)(stackfulTask + 1))[3] = 0x45678123;
        stackfulTask->resumeContext.r4 = entryPoint;
        stackfulTask->resumeContext.r5 = (u32)task;
        stackfulTask->resumeContext.stackPointer = (u32)(stackfulTask + 1) + stackByteCount;
        Task_InitializeResumeContext(&stackfulTask->resumeContext);
    }
    task->creatorTask = gCurrentTask;
    task->id = taskId;
    task->taskState = 0;
    task->next = 0;
    task->unk_06 = 0;
    task->context = 0;
    task->pause = 0;
    task->unk_05 = 0;
    listHead = gTaskListHead;
    if (listHead == 0) {
        gTaskListHead = task;
    } else if (listHead->id > taskId) {
        task->next = listHead;
        gTaskListHead = task;
    } else {
        insertionCursor = listHead;
        for (;;) {
            nextTask = insertionCursor->next;
            if (nextTask == 0) {
                insertionCursor->next = task;
                break;
            }
            if (nextTask->id > taskId) {
                insertionCursor->next = task;
                task->next = nextTask;
                break;
            }
            insertionCursor = nextTask;
        }
    }
    return task;
}
