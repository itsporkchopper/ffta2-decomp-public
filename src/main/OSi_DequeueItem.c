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

void OSi_DequeueItem(T *thread, M *mutex)
{
    M *nextMutex = mutex->next;
    M *prevMutex = mutex->prev;

    if (nextMutex == 0) {
        thread->mutexQueueTail = prevMutex;
    } else {
        nextMutex->prev = prevMutex;
    }
    if (prevMutex == 0) {
        thread->mutexQueueHead = nextMutex;
    } else {
        prevMutex->next = nextMutex;
    }
}
