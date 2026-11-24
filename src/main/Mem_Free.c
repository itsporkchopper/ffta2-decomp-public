#include "types.h"

extern u32 NNS_FndFindContainHeap(void);
extern void NNS_FndFreeToExpHeap(u32 a, u32 b);

void Mem_Free(u32 ptr)
{
    if (ptr == 0) {
        return;
    }
    NNS_FndFreeToExpHeap(NNS_FndFindContainHeap(), ptr);
}
