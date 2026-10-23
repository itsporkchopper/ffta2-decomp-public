#include "types.h"

typedef struct N {
    struct N *next;
    struct N *prev;
} N;

N *func_020415ec(N *a, N *b)
{
    N *p = b->prev;
    if (a == b) {
        a = a->next;
    }
    if (p != 0) {
        p->next = b->next;
    }
    if (b->next != 0) {
        b->next->prev = b->prev;
    }
    b->next = 0;
    b->prev = 0;
    return a;
}
