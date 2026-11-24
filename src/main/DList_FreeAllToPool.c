#include "types.h"

typedef struct N { struct N *prev; struct N *next; } N;

extern void DList_Remove(N *, N **);
extern void Pool_FreeEntry(void *, N *);

void DList_FreeAllToPool(N **head, void *pool)
{
    N *n = *head;
    N *nx;
    goto cond;
body:
    nx = n->next;
    DList_Remove(n, head);
    Pool_FreeEntry(pool, n);
    n = nx;
cond:
    if (n != 0) goto body;
}
