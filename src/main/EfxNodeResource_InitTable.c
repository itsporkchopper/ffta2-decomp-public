#include "types.h"

typedef struct G { void *buf; } G;
extern G *data_02128b84;
extern void *Mem_AllocByCategory(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

void EfxNodeResource_InitTable(void)
{
    G *tableState;
    void *resourceTable = Mem_AllocByCategory(0x200, 0);
    tableState = data_02128b84;
    tableState->buf = resourceTable;
    MI_CpuFill8(data_02128b84->buf, 0, 0x200);
}
