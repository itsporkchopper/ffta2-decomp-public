#include "types.h"

extern u32 NNSi_FndFinalizeHeap(u32 a);

u32 NNS_FndDestroyFrmHeap(u32 a)
{
    return NNSi_FndFinalizeHeap(a);
}
