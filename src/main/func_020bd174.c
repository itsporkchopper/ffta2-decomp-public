#include "types.h"
extern u8 *func_020bca7c(void);
extern void MI_CpuFill8(void *, u32, u32);
void func_020bd174(void) {
    MI_CpuFill8(func_020bca7c() + 0x15d8, 0, 0x14);
}
