#include "types.h"
extern u32 gHeapEntryPools[];
extern u32 gHeapEntryPoolCounts[];
extern void Mem_FreeThunk(u32);
void GraphicsHeap_FreeEntryPools(void) {
    u8 i = 0;
    goto cond;
body:
    if (gHeapEntryPools[i] != 0) {
        Mem_FreeThunk(gHeapEntryPools[i]);
        gHeapEntryPools[i] = 0;
        gHeapEntryPoolCounts[i] = 0;
    }
    i++;
cond:
    if (i < 0x11) goto body;
}
