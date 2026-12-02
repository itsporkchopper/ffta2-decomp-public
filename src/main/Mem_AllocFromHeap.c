#include "types.h"

typedef struct {
    u32 baseAddress, heapHandle;
} E;
extern E *Mem_GetHeapEntry(u32 n);
extern u32 NNS_FndAllocFromExpHeapEx(u32 heap, s32 sizeBytes, s32 alignment);

u32 Mem_AllocFromHeap(u32 heapId, s32 size, u32 unusedParameter, s32 fromFront)
{
    s32 signedAlignment = 0x20;
    E *heapEntry = Mem_GetHeapEntry(heapId);
    if (heapEntry == 0 || size <= 0) {
        return 0;
    }
    if (heapEntry->heapHandle == 0) {
        return 0;
    }
    if (fromFront == 0) {
        signedAlignment = -0x20;
    }
    return NNS_FndAllocFromExpHeapEx(heapEntry->heapHandle, size, signedAlignment);
}
