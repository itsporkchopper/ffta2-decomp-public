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

N *ExpHeap_InsertBlockAfter(L2 *l, N *n, N *after)
{
    N *x;

    n->prev = after;
    if (after != 0) {
        x = after->next;
        after->next = n;
    } else {
        x = (N *)l->head;
        l->head = (u8 *)n;
    }
    n->next = x;
    if (x != 0) {
        x->prev = n;
    } else {
        l->tail = (u8 *)n;
    }
    return n;
}
