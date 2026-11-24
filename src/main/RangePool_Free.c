#include "types.h"
typedef struct N { struct N *next; u8 p[0xc]; u32 rangeStart; } N;
typedef struct { u8 p[0xc]; N *allocations; } S;
extern N *RangePool_FindAllocation(S *s, u32 v);
extern N *List_Remove(N *h, N *n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
void RangePool_Free(S *pool, u32 rangeStart)
{
    N *allocation = RangePool_FindAllocation(pool, rangeStart);
    if (allocation == 0) return;
    pool->allocations = List_Remove(pool->allocations, allocation);
    MI_CpuFill8(allocation, 0, 0x18);
}
