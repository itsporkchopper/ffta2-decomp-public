#include "types.h"

extern void MIi_CpuClear32(u32 a, u32 b, u32 c);

u32 FrmHeap_AllocateTail(u32 *h, u32 size, u32 align)
{
    u32 end = h[1];
    u32 a = align - 1;
    u32 p = ~a & (end - size);
    u32 n;
    if (p < h[0]) {
        return 0;
    }
    n = end - p;
    if (((u8)h[-1]) & 1) {
        MIi_CpuClear32(0, p, n);
    }
    h[1] = p;
    return p;
}
