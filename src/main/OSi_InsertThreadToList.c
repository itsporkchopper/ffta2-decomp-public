#include "types.h"

typedef struct T {
    u8 pad0[0x68];
    struct T *next;
    u32 pad6c;
    u32 prio;
} T;

extern struct { u8 pad[0x2c]; T *threadList; } gOsThreadState;

void OSi_InsertThreadToList(T *thread)
{
    T *c;
    T *prev;
    T *threadList;

    prev = 0;
    threadList = gOsThreadState.threadList;
    c = threadList;
    for (; c != 0 && c->prio < thread->prio; c = c->next) {
        prev = c;
    }
    if (prev == 0) {
        thread->next = threadList;
        gOsThreadState.threadList = thread;
    } else {
        thread->next = prev->next;
        prev->next = thread;
    }
}
