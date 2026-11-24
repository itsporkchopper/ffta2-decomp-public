#include "types.h"
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern u8 data_027e1328[];
void func_ov000_01ffd268(void *a)
{
    MI_CpuCopy8(data_027e1328, a, 0x40);
}
