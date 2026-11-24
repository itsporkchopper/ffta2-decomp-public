#include "types.h"

extern void *Mem_AllocByCategory(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

typedef struct { void *p; } G;
extern G *data_02128b64;

void func_02028db8(void)
{
    data_02128b64->p = Mem_AllocByCategory(0x80, 0);
    MI_CpuFill8(data_02128b64->p, 0, 0x80);
}
