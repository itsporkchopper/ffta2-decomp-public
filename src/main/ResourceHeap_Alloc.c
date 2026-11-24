#include "types.h"
extern u8 gResourceHeaps[];
extern u8 gResourceHeapEntryPools[];
extern s32 Heap_AllocHead(void *, u32, void *, s32);
s32 ResourceHeap_Alloc(u32 a, u32 sz)
{
    s32 r;
    if (sz == 0) return 0;
    if (sz & 3) sz += 4 - (sz & 3);
    if (a == 4) {
        r = Heap_AllocHead(gResourceHeaps + a * 0x14, sz, gResourceHeapEntryPools, 3);
    } else {
        r = Heap_AllocHead(gResourceHeaps + a * 0x14, sz, gResourceHeapEntryPools, 4);
    }
    if (r == -1) r = 0;
    return r;
}
