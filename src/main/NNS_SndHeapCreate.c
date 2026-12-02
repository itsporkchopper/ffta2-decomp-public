#include "types.h"
extern u32 NNS_FndCreateFrmHeapEx(u32 startAddress, u32 sizeBytes, u32 options);
extern u32 NnsSoundHeap_Init(u32 a, u32 b);
extern void NNS_FndDestroyFrmHeap(u32 a);
u32 NNS_SndHeapCreate(u32 startAddress, u32 sizeBytes)
{
    u32 alignedStart;
    u32 endAddress;
    u32 bufferBytes;
    u32 frameHeap;
    alignedStart = startAddress + 3;
    endAddress = startAddress + sizeBytes;
    alignedStart &= ~3;
    if (alignedStart > endAddress) return 0;
    bufferBytes = endAddress - alignedStart;
    if (bufferBytes < 0x10) return 0;
    frameHeap = NNS_FndCreateFrmHeapEx(alignedStart + 0x10, bufferBytes - 0x10, 0);
    if (frameHeap == 0) return 0;
    if (NnsSoundHeap_Init(alignedStart, frameHeap) != 0) return alignedStart;
    NNS_FndDestroyFrmHeap(frameHeap);
    return 0;
}
