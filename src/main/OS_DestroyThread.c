#include "types.h"

typedef struct T {
    u8 pad0[0x64];
    u32 state;
    u8 pad68[0x10];
    void *waitQueue;
    u8 pad7c[0x20];
    u32 joinQueueHead;
} T;

extern struct { u8 pad[0x28]; T *currentThread; } gOsThreadState;

extern u32 OS_DisableInterrupts(void);
extern void OSi_ExitThread_Destroy(void);
extern void OS_DisableScheduler(void);
extern void OSi_UnlockAllMutex(T *);
extern void OSi_CancelThreadAlarmForSleep(T *);
extern void OSi_RemoveSpecifiedLinkFromQueue(void *, T *);
extern void OSi_RemoveThreadFromList(T *);
extern void OS_WakeupThread(void *);
extern void OS_EnableScheduler(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_RescheduleThread(void);

void OS_DestroyThread(T *thread)
{
    u32 savedInterrupts = OS_DisableInterrupts();

    if (gOsThreadState.currentThread == thread) {
        OSi_ExitThread_Destroy();
    }
    OS_DisableScheduler();
    OSi_UnlockAllMutex(thread);
    OSi_CancelThreadAlarmForSleep(thread);
    if (thread->waitQueue != 0) {
        OSi_RemoveSpecifiedLinkFromQueue(thread->waitQueue, thread);
    }
    OSi_RemoveThreadFromList(thread);
    thread->state = 2;
    OS_WakeupThread(&thread->joinQueueHead);
    OS_EnableScheduler();
    OS_RestoreInterrupts(savedInterrupts);
    OS_RescheduleThread();
}
