#include "types.h"
extern u32 ResourceHeap_AllocArenaTail(u32 n);
extern void MI_CpuFill8(u32 a, u32 b, u32 c);
extern u32 gResourceHeapEntryPools[];
extern u32 gResourceHeapEntryPoolCounts[];
void ResourceHeap_InitEntryPool(u32 entryCount)
{
    s32 i = 0;
    s32 z = 0;
    goto cond;
body:
    if (i != 3) {
        gResourceHeapEntryPools[i] = z;
        gResourceHeapEntryPoolCounts[i] = z;
    }
    i++;
cond:
    if (i < 0x11) goto body;
    gResourceHeapEntryPools[0x15] = entryCount;
    gResourceHeapEntryPools[4] = ResourceHeap_AllocArenaTail((entryCount * 0x14 + 0x1f) & ~0x1f);
    MI_CpuFill8(gResourceHeapEntryPools[4], 0, gResourceHeapEntryPools[0x15] * 0x14);
}
