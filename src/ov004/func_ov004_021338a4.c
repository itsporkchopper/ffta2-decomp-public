#include "types.h"
#pragma opt_strength_reduction off
u8 *func_ov004_021338a4(u8 *a) {
    u32 i = 0;
    goto cond;
body:
    if (*(u32 *)(a + 0x9000 + 0xdc0 + i * 0x18) == 0) return a + 0x9db8 + i * 0x18;
    i++;
cond:
    if (i < 0x18) goto body;
    return 0;
}
