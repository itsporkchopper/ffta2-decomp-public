#pragma opt_lifetimes off
#include "types.h"
typedef struct { u32 entryBuffers[0x11]; u32 entryCounts[0x11]; } G;
extern G gHeapEntryPools;
extern void MI_CpuFill8(void *, u32, u32);
extern void *Mem_AllocSigned(u32, u32);
#define ALLOC_ALL(L) i = 0; \
    goto c##L; \
b##L: \
    if (((u32 *)((u8 *)&gHeapEntryPools + 0x44))[i] != 0) { \
        gHeapEntryPools.entryBuffers[i] = (u32)Mem_AllocSigned(i, ((u32 *)((u8 *)&gHeapEntryPools + 0x44))[i] * 0x14); \
        MI_CpuFill8((void *)gHeapEntryPools.entryBuffers[i], 0, ((u32 *)((u8 *)&gHeapEntryPools + 0x44))[i] * 0x14); \
    } \
    i++; \
c##L: \
    if (i < 0x11) goto b##L;
void GraphicsHeap_InitEntryPools(u32 mode) {
    u8 i;
    MI_CpuFill8(&gHeapEntryPools, 0, 0x88);
    switch (mode) {
    default:
        gHeapEntryPools.entryCounts[3] = 0x80;
        gHeapEntryPools.entryCounts[4] = 0x40;
        ALLOC_ALL(A)
        return;
    case 2:
    case 3:
        gHeapEntryPools.entryCounts[3] = 0x80;
        gHeapEntryPools.entryCounts[4] = 0x80;
        gHeapEntryPools.entryCounts[6] = 0x40;
        ALLOC_ALL(B)
        return;
    case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        gHeapEntryPools.entryCounts[3] = 0x40;
        gHeapEntryPools.entryCounts[4] = 0x80;
        gHeapEntryPools.entryCounts[6] = 0x40;
        ALLOC_ALL(C)
        return;
    }
}
