#include "types.h"
extern u32 gResourceHeapEntryPools[];
void ResourceHeap_ClearEntryPool(void)
{
    gResourceHeapEntryPools[4] = 0;
    gResourceHeapEntryPools[0x15] = 0;
}
