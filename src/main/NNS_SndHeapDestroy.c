#include "types.h"
extern void NNS_SndHeapClear(u32 *p);
extern void NNS_FndDestroyFrmHeap(u32 a);
void NNS_SndHeapDestroy(u32 *p)
{
    NNS_SndHeapClear(p);
    NNS_FndDestroyFrmHeap(p[0]);
}
