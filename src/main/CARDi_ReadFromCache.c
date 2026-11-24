#include "types.h"
typedef struct { u8 pad[0x1c]; u32 f1c; u32 f20; u32 f24; } G;
extern G gCardCommonAndThreadStack;
extern void MI_CpuCopy8(u32, u32, u32);
BOOL CARDi_ReadFromCache(u8 *p) {
    G *g = (G *)(u32)&gCardCommonAndThreadStack;
    u32 a = ((volatile G *)g)->f1c & -0x200;
    if (a == *(u32 *)(p + 8)) {
        u32 off = g->f1c - a;
        u32 n = 0x200 - off;
        if (n > g->f24) n = g->f24;
        MI_CpuCopy8((u32)(p + 0x20 + off), g->f20, n);
        g->f1c += n;
        g->f20 += n;
        g->f24 -= n;
    }
    return g->f24 != 0;
}
