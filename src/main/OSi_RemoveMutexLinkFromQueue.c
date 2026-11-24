#include "types.h"

typedef struct T {
    u8 pad0[0x10];
    struct T *next;
    struct T *prev;
} T;

typedef struct { T *head; T *tail; } L;

T *OSi_RemoveMutexLinkFromQueue(L *l)
{
    T *t = l->head;
    T *n;

    if (t != 0) {
        n = t->next;
        l->head = n;
        if (n != 0) {
            n->prev = 0;
        } else {
            l->tail = 0;
        }
    }
    return t;
}
