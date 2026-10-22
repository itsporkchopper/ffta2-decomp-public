#include "types.h"
u32 func_020046d0(void) {
    s32 b = (*(vu16 *)0x0400100a & 0x1f00) >> 8;
    return 0x06200000 + (b << 11);
}
