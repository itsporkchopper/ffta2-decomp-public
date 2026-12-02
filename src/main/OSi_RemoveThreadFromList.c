#include "types.h"

typedef struct T {
    u8 pad0[0x68];
    struct T *next;
} T;

extern struct { u8 pad[0x2c]; T *threadList; } gOsThreadState;

void OSi_RemoveThreadFromList(T *t)
{
    T *prev = 0;
    T *c = gOsThreadState.threadList;

    while (c != 0 && c != t) {
        prev = c;
        c = c->next;
    }
    if (prev == 0) {
        gOsThreadState.threadList = t->next;
    } else {
        prev->next = t->next;
    }
}
