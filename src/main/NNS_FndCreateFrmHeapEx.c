#include "types.h"

extern u32 FrmHeap_Init(u32 start, u32 end, u32 b);

u32 NNS_FndCreateFrmHeapEx(u32 start, u32 size, u32 b)
{
    u32 end = (size + start) & ~3;
    start = (start + 3) & ~3;
    if (start > end || end - start < 0x30) {
        return 0;
    }
    return FrmHeap_Init(start, end, b);
}
