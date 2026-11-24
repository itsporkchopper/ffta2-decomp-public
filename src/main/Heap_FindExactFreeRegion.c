#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 a; u32 sz; } N;
typedef struct L { u32 f0; u32 f4; N *head; } L;

N *Heap_FindExactFreeRegion(L *l, u32 s)
{
    N *n = l->head;
    goto cond;
body:
    if (s == n->sz) {
        return n;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
