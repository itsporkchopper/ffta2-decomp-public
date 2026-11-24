#include "types.h"

extern void FrmHeap_FreeHead(u32 h);
extern void FrmHeap_FreeTail(u32 h);

void NNS_FndFreeToFrmHeap(u32 h, u32 flags)
{
    if (flags & 1) {
        FrmHeap_FreeHead(h);
    }
    if (flags & 2) {
        FrmHeap_FreeTail(h);
    }
}
