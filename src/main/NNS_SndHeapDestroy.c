#include "types.h"
extern void NNS_SndHeapClear(u32 *heap);
extern void NNS_FndDestroyFrmHeap(u32 a);
void NNS_SndHeapDestroy(u32 *heap)
{
    NNS_SndHeapClear(heap);
    NNS_FndDestroyFrmHeap(heap[0]);
}
