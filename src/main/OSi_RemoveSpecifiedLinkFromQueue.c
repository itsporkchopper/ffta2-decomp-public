#include "types.h"

typedef struct T {
    u8 pad0[0x7c];
    struct T *prev;
    struct T *next;
} T;

typedef struct { T *head; T *tail; } L;

T *OSi_RemoveSpecifiedLinkFromQueue(L *l, T *t)
{
    T *c;
    T *n;
    T *p;

    p = l->head;
    c = p;

    for (; c != 0; c = n) {
        n = c->next;
        if (c == t) {
            if (p == c) {
                p = c->prev;
                l->head = n;
            } else {
                p = c->prev;
                p->next = n;
            }
            if (l->tail == c) {
                l->tail = p;
            } else {
                n->prev = p;
            }
            break;
        }
    }
    return c;
}
