#include "types.h"
typedef struct { u32 f0; void *list; void *cur; } G;
extern G data_021299e8;
extern void func_02053188(void);
extern void *Mem_AllocSigned(s32 a, s32 b);
extern void MI_CpuFill8(void *a, s32 b, s32 c);
void func_02053260(void)
{
    data_021299e8.list = 0;
    func_02053188();
    data_021299e8.list = Mem_AllocSigned(3, 0x64);
    MI_CpuFill8(data_021299e8.list, 0, 0x64);
}
