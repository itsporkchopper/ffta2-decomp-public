#include "types.h"
extern u8 data_0212f32c[];
extern void MI_CpuFill8(void *, s32, s32);
void func_020a3c9c(void) {
    MI_CpuFill8(data_0212f32c, 0, 0x1e0);
}
