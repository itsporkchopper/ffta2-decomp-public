#include "types.h"

extern void MIi_CpuClear32(u32 a, u32 b, u32 c);

u32 FrmHeap_AllocateHead(u32 *h, u32 size, u32 align)
{
    u32 cur = h[0];
    u32 a = align - 1;
    u32 p = ~a & (a + cur);
    u32 end = size + p;
    u32 n;
    if (end > h[1]) {
        return 0;
    }
    n = end - cur;
    if (((u8)h[-1]) & 1) {
        MIi_CpuClear32(0, cur, n);
    }
    h[0] = end;
    return p;
}
