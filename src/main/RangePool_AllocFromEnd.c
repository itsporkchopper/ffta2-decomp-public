#include "types.h"
typedef struct RangePoolAllocation { struct RangePoolAllocation *next; struct RangePoolAllocation *prev; u32 f8; u32 fc; u32 rangeStart; u32 size; } RangePoolAllocation;
typedef struct { u32 rangeStart; u32 rangeEnd; u32 entryCount; RangePoolAllocation *allocations; } RangePool;
extern RangePoolAllocation *RangePool_FindFreeEntry(RangePool *pool);
s32 RangePool_AllocFromEnd(RangePool *pool, u32 size)
{
    RangePoolAllocation *freeEntry;
    RangePoolAllocation *allocation;
    u32 allocationStart;
    u32 gap;
    u32 gapEnd;
    RangePoolAllocation *tailAllocation;
    freeEntry = RangePool_FindFreeEntry(pool);
    if (freeEntry == 0) return -1;
    tailAllocation = pool->allocations;
    if (tailAllocation == 0) {
        if (pool->rangeEnd - pool->rangeStart < size) return -1;
        pool->allocations = freeEntry;
        freeEntry->rangeStart = pool->rangeEnd - size;
        freeEntry->size = size;
        return freeEntry->rangeStart;
    }
    allocation = tailAllocation;
    goto cond;
body:
    {
        if (allocation->prev == 0) { gapEnd = pool->rangeEnd; gap = gapEnd - (allocation->rangeStart + allocation->size); allocationStart = gapEnd - size; } else { gapEnd = allocation->prev->rangeStart; gap = gapEnd - (allocation->rangeStart + allocation->size); allocationStart = gapEnd - size; }
        if ((s32)gap >= (s32)size) {
            freeEntry->rangeStart = allocationStart;
            freeEntry->size = size;
            freeEntry->next = allocation;
            freeEntry->prev = allocation->prev;
            allocation->prev = freeEntry;
            if (freeEntry->prev != 0) freeEntry->prev->next = freeEntry; else pool->allocations = freeEntry;
            return freeEntry->rangeStart;
        }
        tailAllocation = allocation;
        allocation = allocation->next;
    }
cond:
    if (allocation != 0) goto body;
    if ((s32)(tailAllocation->rangeStart - pool->rangeStart) < (s32)size) return -1;
    freeEntry->rangeStart = tailAllocation->rangeStart - size;
    freeEntry->size = size;
    tailAllocation->next = freeEntry;
    freeEntry->prev = tailAllocation;
    return freeEntry->rangeStart;
}
