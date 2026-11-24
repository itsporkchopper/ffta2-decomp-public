#include "types.h"
extern u8 data_021298ac;
extern u8 data_021298b0[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void func_020477e0(void)
{
    data_021298ac = 0;
    MI_CpuFill8(data_021298b0, 0, 0x20);
}
