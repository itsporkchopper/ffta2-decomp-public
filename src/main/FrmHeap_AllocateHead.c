#include "types.h"

extern void MIi_CpuClear32(u32 a, u32 b, u32 c);

u32 FrmHeap_AllocateHead(u32 *frameHeapHead, u32 sizeBytes, u32 alignment)
{
    u32 headAllocator = frameHeapHead[0];
    u32 alignmentMask = alignment - 1;
    u32 alignedStart = ~alignmentMask & (alignmentMask + headAllocator);
    u32 newHead = sizeBytes + alignedStart;
    u32 consumedBytes;
    if (newHead > frameHeapHead[1]) {
        return 0;
    }
    consumedBytes = newHead - headAllocator;
    if (((u8)frameHeapHead[-1]) & 1) {
        MIi_CpuClear32(0, headAllocator, consumedBytes);
    }
    frameHeapHead[0] = newHead;
    return alignedStart;
}
