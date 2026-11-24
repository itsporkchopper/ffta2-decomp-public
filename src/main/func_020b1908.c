#include "types.h"

extern u8 data_02130fc8[];
extern struct { u32 pad; void *p; } data_02130f4c;
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);

void func_020b1908(void)
{
    MI_CpuFill8(data_02130fc8, 0, 0xe4);
    data_02130f4c.p = Mem_AllocFromHeap(3, 0x1500, 2, 1);
    MI_CpuFill8(data_02130f4c.p, 0, 0x1500);
}
