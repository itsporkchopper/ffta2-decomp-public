#include "types.h"

typedef struct {
    u32 a, b;
} E;
extern E *Mem_GetHeapEntry(u32 n);
extern u32 NNS_FndGetAllocatableSizeForExpHeapEx(u32 heap, u32 alignment);

u32 Mem_GetLargestAllocatableSize(u32 heapId)
{
    return NNS_FndGetAllocatableSizeForExpHeapEx(Mem_GetHeapEntry(heapId)->b, 0x20);
}
