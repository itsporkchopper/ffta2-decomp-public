#include "types.h"
extern void func_020f591c(u32 a, u32 b);
s32 EventScript_OpWriteSavedThreeBitValue(void *s, u8 *a) {
    func_020f591c((u16)(a[2] | (a[3] << 8)), a[4]);
    return 0x10;
}
