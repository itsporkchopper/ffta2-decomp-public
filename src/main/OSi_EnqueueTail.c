#include "types.h"

typedef struct M {
    u8 pad[0x10];
    struct M *next;
    struct M *prev;
} M;

typedef struct {
    u8 pad[0x88];
    M *mutexQueueHead;
    M *mutexQueueTail;
} T;

void OSi_EnqueueTail(T *thread, M *mutex)
{
    M *tailMutex = thread->mutexQueueTail;

    if (tailMutex == 0) {
        thread->mutexQueueHead = mutex;
    } else {
        tailMutex->next = mutex;
    }
    mutex->prev = tailMutex;
    mutex->next = 0;
    thread->mutexQueueTail = mutex;
}
