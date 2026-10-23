#include "types.h"

typedef struct N {
    struct N *next;
    struct N *prev;
} N;

N *func_020415d8(N *a, N *b)
{
    if (a != 0) {
        b->next = a;
        a->prev = b;
    }
    return b;
}
