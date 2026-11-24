#include "types.h"

typedef struct T {
    u8 pad0[4];
    u32 contextR0;
    u8 pad8[0x34];
    u32 contextLr;
    u8 pad40[0x24];
    u32 state;
    u32 pad68;
    u32 id;
    u32 priority;
    u32 profiler;
    u32 waitQueue;
    u32 waitPrev;
    u32 waitNext;
    u32 mutex;
    u32 mutexQueueHead;
    u32 mutexQueueTail;
    u32 stackTop;
    u32 stackBottom;
    u32 stackWarningOffset;
    u32 joinQueueHead;
    u32 joinQueueTail;
    u32 specific[3];
    u32 alarmForSleep;
} T;

extern u32 OS_DisableInterrupts(void);
extern u32 OSi_GetUnusedThreadId(void);
extern void OSi_InsertThreadToList(T *);
extern void OS_InitContext(T *, void *, u8 *);
extern void MIi_CpuClear32(u32, void *, u32);
extern void OS_SetThreadDestructor(T *, u32);
extern void OS_ExitThread(void);
extern void OS_RestoreInterrupts(u32);

void OS_CreateThread(T *thread, void *entryFunc, u32 arg, u8 *stack, u32 stackSize, u32 priority)
{
    u32 savedInterrupts;
    s32 id;

    savedInterrupts = OS_DisableInterrupts();
    id = OSi_GetUnusedThreadId();
    thread->priority = priority;
    thread->id = (u32)id;
    thread->state = 0;
    thread->profiler = 0;
    OSi_InsertThreadToList(thread);
    thread->stackBottom = (u32)stack;
    thread->stackTop = (u32)stack - stackSize;
    thread->stackWarningOffset = 0;
    *(u32 *)(thread->stackBottom - 4) = 0xfddb597d;
    *(u32 *)thread->stackTop = 0x7bf9dd5b;
    thread->joinQueueHead = thread->joinQueueTail = 0;
    OS_InitContext(thread, entryFunc, (u8 *)((u32)stack - 4));
    thread->contextR0 = arg;
    thread->contextLr = (u32)OS_ExitThread;
    MIi_CpuClear32(0, (void *)((u32)stack - stackSize + 4), stackSize - 8);
    thread->mutex = 0;
    thread->mutexQueueHead = 0;
    thread->mutexQueueTail = 0;
    OS_SetThreadDestructor(thread, 0);
    thread->waitQueue = 0;
    thread->waitNext = 0;
    thread->waitPrev = 0;
    MIi_CpuClear32(0, &thread->specific, 0xc);
    thread->alarmForSleep = 0;
    OS_RestoreInterrupts(savedInterrupts);
}
