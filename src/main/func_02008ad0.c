#include "types.h"
extern u32 data_0211ed18[];
extern void OS_DisableIrqMask(u32);
void func_02008ad0(void) {
    if (*(u16 *)data_0211ed18 != 0) return;
    *(u16 *)data_0211ed18 = 1;
    data_0211ed18[3] = 0;
    data_0211ed18[4] = 0;
    OS_DisableIrqMask(0x4);
    data_0211ed18[2] = 0;
    data_0211ed18[1] = 0;
}
