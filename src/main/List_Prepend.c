#include "types.h"

typedef struct N {
    struct N *next;
    struct N *prev;
} N;

N *List_Prepend(N *a, N *b)
{
    if (a != 0) {
        b->next = a;
        a->prev = b;
    }
    return b;
}
