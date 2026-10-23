#include "types.h"

typedef struct N {
    struct N *next;
    struct N *prev;
} N;

N *func_020415a0(N *a, N *b)
{
    N *t;
    if (a == 0) {
        return b;
    }
    t = a;
    while (t->next != 0) {
        t = t->next;
    }
    t->next = b;
    b->prev = t;
    return a;
}
