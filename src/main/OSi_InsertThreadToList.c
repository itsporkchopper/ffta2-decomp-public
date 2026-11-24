#include "types.h"

typedef struct T {
    u8 pad0[0x68];
    struct T *next;
    u32 pad6c;
    u32 prio;
} T;

extern struct { u8 pad[0x2c]; T *head; } gOsThreadState;

void OSi_InsertThreadToList(T *t)
{
    T *c;
    T *prev;
    T *h;

    prev = 0;
    h = gOsThreadState.head;
    c = h;
    for (; c != 0 && c->prio < t->prio; c = c->next) {
        prev = c;
    }
    if (prev == 0) {
        t->next = h;
        gOsThreadState.head = t;
    } else {
        t->next = prev->next;
        prev->next = t;
    }
}
