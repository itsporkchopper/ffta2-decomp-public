#include "types.h"
typedef struct N { struct N *next; u8 p[0xc]; u32 rangeStart; } N;
typedef struct { u8 p[0xc]; N *allocations; } S;
N *RangePool_FindAllocation(S *pool, u32 rangeStart)
{
    N *allocation = pool->allocations;
    goto cond;
body:
    if (allocation->rangeStart == rangeStart) return allocation;
    allocation = allocation->next;
cond:
    if (allocation != 0) goto body;
    return 0;
}
