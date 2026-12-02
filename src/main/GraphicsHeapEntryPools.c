#include "types.h"

// linker-alias: gHeapEntryPoolCounts gHeapEntryPools 0x44 .bss
typedef struct {
    u32 entryBuffers[0x11];
    u32 entryCounts[0x11];
} GraphicsHeapEntryPools;

GraphicsHeapEntryPools gHeapEntryPools;
extern void MI_CpuFill8(void *, u32, u32);
extern void *Mem_AllocSigned(u32, u32);

#pragma push
#pragma opt_lifetimes off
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
#pragma pop

extern u32 gHeapEntryPoolCounts[];
extern void Mem_FreeThunk(u32);
void GraphicsHeap_FreeEntryPools(void) {
    u8 i = 0;
    goto cond;
body:
    if (gHeapEntryPools.entryBuffers[i] != 0) {
        Mem_FreeThunk(gHeapEntryPools.entryBuffers[i]);
        gHeapEntryPools.entryBuffers[i] = 0;
        gHeapEntryPoolCounts[i] = 0;
    }
    i++;
cond:
    if (i < 0x11) goto body;
}
