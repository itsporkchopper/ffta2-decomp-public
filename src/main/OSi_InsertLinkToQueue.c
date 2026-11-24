#include "types.h"

typedef struct T {
    u8 pad0[0x70];
    u32 prio;
    u8 pad74[8];
    struct T *prev;
    struct T *next;
} T;

typedef struct { T *head; T *tail; } L;

void OSi_InsertLinkToQueue(L *l, T *t)
{
    T *c = l->head;
    T *p;

    for (; c != 0 && c->prio <= t->prio; c = c->next) {
        if (c == t) {
            return;
        }
    }
    if (c == 0) {
        p = l->tail;
        if (p == 0) {
            l->head = t;
        } else {
            p->next = t;
        }
        t->prev = p;
        t->next = 0;
        l->tail = t;
    } else {
        p = c->prev;
        if (p == 0) {
            l->head = t;
        } else {
            p->next = t;
        }
        t->prev = p;
        t->next = c;
        c->prev = t;
    }
}
