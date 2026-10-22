#include "types.h"

typedef struct M {
    u8 pad[0x10];
    struct M *next;
    struct M *prev;
} M;

typedef struct {
    u8 pad[0x88];
    M *head;
    M *tail;
} T;

void func_02007ab4(T *t, M *m)
{
    M *next = m->next;
    M *prev = m->prev;

    if (next == 0) {
        t->tail = prev;
    } else {
        next->prev = prev;
    }
    if (prev == 0) {
        t->head = next;
    } else {
        prev->next = next;
    }
}
