#include "types.h"

typedef struct N { struct N *next; struct N *prev; } N;

N *OsHeap_AddListFront(N *prev, N *n)
{
    n->prev = prev;
    n->next = 0;
    if (prev != 0) {
        prev->next = n;
    }
    return n;
}
