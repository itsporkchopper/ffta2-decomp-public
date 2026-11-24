#include "types.h"

typedef struct G { void *buf; } G;
extern G *data_02128b84;
extern void *Mem_AllocByCategory(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

void func_0202f3bc(void)
{
    G *g;
    void *r = Mem_AllocByCategory(0x200, 0);
    g = data_02128b84;
    g->buf = r;
    MI_CpuFill8(data_02128b84->buf, 0, 0x200);
}
