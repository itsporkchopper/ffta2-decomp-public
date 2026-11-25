#include "types.h"

extern u8 gUiObjectRegistry[];
extern struct { u32 pad; void *objectPool; } data_02130f4c;
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);

void UiObj_InitRegistryAndPool(void)
{
    MI_CpuFill8(gUiObjectRegistry, 0, 0xe4);
    data_02130f4c.objectPool = Mem_AllocFromHeap(3, 0x1500, 2, 1);
    MI_CpuFill8(data_02130f4c.objectPool, 0, 0x1500);
}
