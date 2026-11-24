#include "types.h"

typedef struct {
    u8 *head;
    u8 *tail;
} L2;

typedef struct N {
    u8 pad[8];
    struct N *prev;
    struct N *next;
} N;

N *ExpHeap_RemoveBlock(L2 *l, N *n)
{
    N *p = n->prev;
    N *x = n->next;

    if (p != 0) {
        p->next = x;
    } else {
        l->head = (u8 *)x;
    }
    if (x != 0) {
        x->prev = p;
    } else {
        l->tail = (u8 *)p;
    }
    return p;
}
