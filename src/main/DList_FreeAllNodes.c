#include "types.h"

typedef struct N {
    u32 f0;
    struct N *next;
} N;

extern void DList_Remove(N *, N *);
extern void Mem_FreeAny(N *);

void DList_FreeAllNodes(N *head)
{
    N *p = (N *)head->f0;
    N *next;

    goto cond;
body:
    next = p->next;
    DList_Remove(p, head);
    Mem_FreeAny(p);
    p = next;
cond:
    if (p != 0) goto body;
}
