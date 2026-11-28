#include "types.h"

typedef struct T {
    s16 id; s8 taskState; s8 type; s8 pause; u8 f5; u8 f6; u8 pad7;
    u32 context; u32 yieldCallback; u32 directEntryPoint; struct T *next; u32 creatorTask;
    u32 contextR4; struct T *contextR5; u8 pad24[0x18]; u32 contextStackPointer; u8 pad40[4];
    u32 preResumeCallback; u32 postResumeCallback; s32 resumeDelayFrames; s32 stackByteCount; u32 f54; u32 f58; u32 f5c; u32 f60;
} T;
extern T *gTaskListHead;
extern T *gCurrentTask;
extern T *Mem_AllocFromHeap(u32 heapId, s32 byteCount, u32 unusedParameter, s32 fromFront);
extern void Task_NoopCallback(void);
extern void Task_SaveContextAndYieldToScheduler(void);
extern void Task_InitializeResumeContext(void *resumeContext);

#pragma opt_propagation off
T *Task_Create(u32 heapId, u32 entryPoint, s32 stackByteCount, s16 id)
{
    T *task;
    T *listHead;
    T *insertionCursor;
    T *nextTask;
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
        task->yieldCallback = (u32)Task_NoopCallback;
        task->directEntryPoint = entryPoint;
    } else {
        allocationByteCount = (stackByteCount + 0x77) & ~0x1f;
        allocateFromFront = allocationByteCount < 0 ? 0 : (allocationByteCount = allocationByteCount, 1);
        if (allocationByteCount < 0) allocationByteCount = -allocationByteCount;
        task = Mem_AllocFromHeap(heapId, allocationByteCount, 1, allocateFromFront);
        task->type = 1;
        task->yieldCallback = (u32)Task_SaveContextAndYieldToScheduler;
        task->resumeDelayFrames = 1;
        task->directEntryPoint = 0;
        task->preResumeCallback = 0;
        task->postResumeCallback = 0;
        task->stackByteCount = stackByteCount;
        task->f54 = 0x12345678;
        task->f58 = 0x23456781;
        task->f5c = 0x34567812;
        task->f60 = 0x45678123;
        task->contextR4 = entryPoint;
        task->contextR5 = task;
        task->contextStackPointer = (u32)task + 0x54 + stackByteCount;
        Task_InitializeResumeContext((u8 *)task + 0x1c);
    }
    task->creatorTask = (u32)gCurrentTask;
    task->id = id;
    task->taskState = 0;
    task->next = 0;
    task->f6 = 0;
    task->context = 0;
    task->pause = 0;
    task->f5 = 0;
    listHead = gTaskListHead;
    if (listHead == 0) {
        gTaskListHead = task;
    } else if (listHead->id > id) {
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
            if (nextTask->id > id) {
                insertionCursor->next = task;
                task->next = nextTask;
                break;
            }
            insertionCursor = nextTask;
        }
    }
    return task;
}
