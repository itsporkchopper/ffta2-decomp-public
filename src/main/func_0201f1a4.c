#include "types.h"

extern u32 NNS_FndGetSizeForMBlockExpHeap(u32 a);

u32 func_0201f1a4(u32 a)
{
    if (a == 0) {
        return 0;
    }
    return NNS_FndGetSizeForMBlockExpHeap(a);
}
