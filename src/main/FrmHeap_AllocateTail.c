#include "types.h"

extern void MIi_CpuClear32(u32 a, u32 b, u32 c);

u32 FrmHeap_AllocateTail(u32 *frameHeapHead, u32 sizeBytes, u32 alignment)
{
    u32 tailAllocator = frameHeapHead[1];
    u32 alignmentMask = alignment - 1;
    u32 newTail = ~alignmentMask & (tailAllocator - sizeBytes);
    u32 consumedBytes;
    if (newTail < frameHeapHead[0]) {
        return 0;
    }
    consumedBytes = tailAllocator - newTail;
    if (((u8)frameHeapHead[-1]) & 1) {
        MIi_CpuClear32(0, newTail, consumedBytes);
    }
    frameHeapHead[1] = newTail;
    return newTail;
}
