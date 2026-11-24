#include "types.h"
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern u8 data_027e1328[];
void func_ov000_01ffd224(void *a)
{
    MI_CpuCopy8(a, data_027e1328, 0x40);
}
