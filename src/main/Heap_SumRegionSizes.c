#include "types.h"

typedef struct N { u8 pad[4]; struct N *next; u8 pad2[4]; s32 sizeBytes; } N;

s32 Heap_SumRegionSizes(N *region)
{
    s32 sum = 0;
    goto cond;
body:
    sum += region->sizeBytes;
    region = region->next;
cond:
    if (region != 0) goto body;
    return sum;
}
