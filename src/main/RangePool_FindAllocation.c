#include "types.h"
typedef struct RangePoolAllocation { struct RangePoolAllocation *next; u8 p[0xc]; u32 rangeStart; } RangePoolAllocation;
typedef struct { u8 p[0xc]; RangePoolAllocation *allocations; } RangePool;
RangePoolAllocation *RangePool_FindAllocation(RangePool *pool, u32 rangeStart)
{
    RangePoolAllocation *allocation = pool->allocations;
    goto cond;
body:
    if (allocation->rangeStart == rangeStart) return allocation;
    allocation = allocation->next;
cond:
    if (allocation != 0) goto body;
    return 0;
}
