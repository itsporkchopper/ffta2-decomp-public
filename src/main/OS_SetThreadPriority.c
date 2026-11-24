#include "types.h"

typedef struct T {
    u8 pad0[0x68];
    struct T *next;
    u32 pad6c;
    u32 priority;
} T;

extern struct { u8 pad[0x2c]; T *threadList; } gOsThreadState;
extern T gOsIdleThread;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OSi_InsertThreadToList(T *);
extern void OSi_RescheduleThread(void);

u32 OS_SetThreadPriority(T *thread, u32 priority)
{
    T *candidateThread = gOsThreadState.threadList;
    T *prevThread = 0;
    u32 savedInterrupts = OS_DisableInterrupts();

    while (candidateThread != 0 && candidateThread != thread) {
        prevThread = candidateThread;
        candidateThread = candidateThread->next;
    }
    if (candidateThread == 0 || candidateThread == &gOsIdleThread) {
        OS_RestoreInterrupts(savedInterrupts);
        return 0;
    }
    if (candidateThread->priority != priority) {
        if (prevThread == 0) {
            gOsThreadState.threadList = thread->next;
        } else {
            prevThread->next = thread->next;
        }
        thread->priority = priority;
        OSi_InsertThreadToList(thread);
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(savedInterrupts);
    return 1;
}
