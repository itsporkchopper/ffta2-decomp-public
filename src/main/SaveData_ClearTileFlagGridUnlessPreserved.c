#include "types.h"
extern u8 *func_020bca7c(void);
extern void MI_CpuFill8(void *, u32, u32);
void SaveData_ClearTileFlagGridUnlessPreserved(s32 a) {
    u8 *p = func_020bca7c();
    if (a != 0) return;
    MI_CpuFill8(p + 0x13c4, 0, 0x108);
}
