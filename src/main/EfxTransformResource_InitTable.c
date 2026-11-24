#include "types.h"

extern void *Mem_AllocByCategory(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

typedef struct { void *resources; } G;
extern G *data_02128b64;

void EfxTransformResource_InitTable(void)
{
    data_02128b64->resources = Mem_AllocByCategory(0x80, 0);
    MI_CpuFill8(data_02128b64->resources, 0, 0x80);
}
