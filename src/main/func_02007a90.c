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

void func_02007a90(T *t, M *m)
{
    M *tail = t->tail;

    if (tail == 0) {
        t->head = m;
    } else {
        tail->next = m;
    }
    m->prev = tail;
    m->next = 0;
    t->tail = m;
}
