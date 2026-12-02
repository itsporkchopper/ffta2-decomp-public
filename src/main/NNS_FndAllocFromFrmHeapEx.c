#include "types.h"

extern u32 FrmHeap_AllocateHead(u32 frameHeapHead, u32 size, s32 align);
extern u32 FrmHeap_AllocateTail(u32 frameHeapHead, u32 size, s32 align);

u32 NNS_FndAllocFromFrmHeapEx(u32 heap, u32 sizeBytes, s32 alignment)
{
    if (sizeBytes == 0) {
        sizeBytes = 1;
    }
    sizeBytes = (sizeBytes + 3) & ~3;
    if (alignment >= 0) {
        return FrmHeap_AllocateHead(heap + 0x24, sizeBytes, alignment);
    }
    return FrmHeap_AllocateTail(heap + 0x24, sizeBytes, -alignment);
}
