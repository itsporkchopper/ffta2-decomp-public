#include "types.h"
extern struct { u32 base; u32 remainingBytes; } gResourceHeapArena;
u32 ResourceHeap_AllocArenaTail(u32 sizeBytes)
{
    if (sizeBytes > gResourceHeapArena.remainingBytes) return 0;
    gResourceHeapArena.remainingBytes -= sizeBytes;
    return gResourceHeapArena.base + gResourceHeapArena.remainingBytes;
}
