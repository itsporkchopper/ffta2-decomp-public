#include "types.h"

typedef struct N { struct N *next; struct N *prev; } N;

N *OsHeap_ExtractCell(N *head, N *n)
{
    N *prev = n->prev;

    if (prev != 0) {
        prev->next = n->next;
    }
    if (n->next == 0) {
        return n->prev;
    }
    n->next->prev = n->prev;
    return head;
}
