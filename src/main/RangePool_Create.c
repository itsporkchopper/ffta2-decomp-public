#include "types.h"
typedef struct { u32 rangeStart; u32 rangeEnd; u32 entryCount; } RangePool;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
RangePool *RangePool_Create(u32 rangeStart, u32 rangeEnd, u32 entryCount, void *(*alloc)(u32))
{
    RangePool *pool;
    u32 extraEntryBytes;
    if (rangeStart - rangeEnd == 0) return 0;
    extraEntryBytes = (entryCount - 1) * 0x18;
    pool = alloc(extraEntryBytes + 0x28);
    MI_CpuFill8(pool, 0, extraEntryBytes + 0x28);
    pool->rangeStart = rangeStart;
    pool->rangeEnd = rangeEnd;
    pool->entryCount = entryCount;
    return pool;
}
