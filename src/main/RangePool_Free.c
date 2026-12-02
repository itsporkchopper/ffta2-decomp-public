#include "types.h"
typedef struct RangePoolAllocation { struct RangePoolAllocation *next; u8 p[0xc]; u32 rangeStart; } RangePoolAllocation;
typedef struct { u8 p[0xc]; RangePoolAllocation *allocations; } RangePool;
extern RangePoolAllocation *RangePool_FindAllocation(RangePool *pool, u32 rangeStart);
extern RangePoolAllocation *List_Remove(RangePoolAllocation *h, RangePoolAllocation *n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
void RangePool_Free(RangePool *pool, u32 rangeStart)
{
    RangePoolAllocation *allocation = RangePool_FindAllocation(pool, rangeStart);
    if (allocation == 0) return;
    pool->allocations = List_Remove(pool->allocations, allocation);
    MI_CpuFill8(allocation, 0, 0x18);
}
