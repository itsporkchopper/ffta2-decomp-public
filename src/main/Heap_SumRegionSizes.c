#include "types.h"

typedef struct N { u8 pad[4]; struct N *next; u8 pad2[4]; s32 f; } N;

s32 Heap_SumRegionSizes(N *n)
{
    s32 sum = 0;
    goto cond;
body:
    sum += n->f;
    n = n->next;
cond:
    if (n != 0) goto body;
    return sum;
}
