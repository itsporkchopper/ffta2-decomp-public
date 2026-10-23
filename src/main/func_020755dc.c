#include "types.h"

typedef struct N { struct N *next; u32 pad[1]; struct N *head; u32 pad2; u32 id; } N;

N *func_020755dc(N *a, u32 id)
{
    N *p = a->head;
    goto cond;
body:
    if (p->id == id) return p;
    p = p->next;
cond:
    if (p != 0) goto body;
    return 0;
}
