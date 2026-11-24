#include "types.h"

typedef struct { u32 waitQueueHead, waitQueueTail, ownerThread, lockCount; } M;
typedef struct T {
    u8 pad[0x88];
    u32 mutexQueueHead;
} T;

extern M *OSi_RemoveMutexLinkFromQueue(void *);
extern void OS_WakeupThread(void *);

void OSi_UnlockAllMutex(T *thread)
{
    if (thread->mutexQueueHead == 0) {
        return;
    }
    do {
        M *mutex = OSi_RemoveMutexLinkFromQueue(&thread->mutexQueueHead);
        mutex->lockCount = 0;
        mutex->ownerThread = 0;
        OS_WakeupThread(mutex);
    } while (thread->mutexQueueHead != 0);
}
