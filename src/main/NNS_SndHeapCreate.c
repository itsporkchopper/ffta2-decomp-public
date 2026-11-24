#include "types.h"
extern u32 NNS_FndCreateFrmHeapEx(u32 a, u32 b, u32 c);
extern u32 NnsSoundHeap_Init(u32 a, u32 b);
extern void NNS_FndDestroyFrmHeap(u32 a);
u32 NNS_SndHeapCreate(u32 start, u32 size)
{
    u32 a;
    u32 end;
    u32 n;
    u32 h;
    a = start + 3;
    end = start + size;
    a &= ~3;
    if (a > end) return 0;
    n = end - a;
    if (n < 0x10) return 0;
    h = NNS_FndCreateFrmHeapEx(a + 0x10, n - 0x10, 0);
    if (h == 0) return 0;
    if (NnsSoundHeap_Init(a, h) != 0) return a;
    NNS_FndDestroyFrmHeap(h);
    return 0;
}
