#include "types.h"

typedef struct T {
    u8 pad0[0x64];
    u32 state;
    u8 pad68[0x10];
    void *waitQueue;
    u8 pad7c[0x20];
    u32 joinQueueHead;
} T;

extern struct { u8 pad[8]; T **currentThreadPtr; } gOsThreadState;

extern void OS_DisableScheduler(void);
extern void OSi_UnlockAllMutex(T *);
extern void OSi_RemoveSpecifiedLinkFromQueue(void *, T *);
extern void OSi_RemoveThreadFromList(T *);
extern void OS_WakeupThread(void *);
extern void OS_EnableScheduler(void);
extern void OS_RescheduleThread(void);
extern void OS_Terminate(void);

void OSi_ExitThread_Destroy(void)
{
    T *currentThread = *gOsThreadState.currentThreadPtr;

    OS_DisableScheduler();
    OSi_UnlockAllMutex(currentThread);
    if (currentThread->waitQueue != 0) {
        OSi_RemoveSpecifiedLinkFromQueue(currentThread->waitQueue, currentThread);
    }
    OSi_RemoveThreadFromList(currentThread);
    currentThread->state = 2;
    OS_WakeupThread(&currentThread->joinQueueHead);
    OS_EnableScheduler();
    OS_RescheduleThread();
    OS_Terminate();
}
