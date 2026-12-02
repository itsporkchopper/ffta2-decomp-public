#include "types.h"

extern void FrmHeap_FreeHead(u32 h);
extern void FrmHeap_FreeTail(u32 heapHead);

void NNS_FndFreeToFrmHeap(u32 heap, u32 mode)
{
    if (mode & 1) {
        FrmHeap_FreeHead(heap);
    }
    if (mode & 2) {
        FrmHeap_FreeTail(heap);
    }
}
