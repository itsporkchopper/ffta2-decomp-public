#include "types.h"
u32 G2_GetBG1ScrPtr(void) {
    s32 b = (*(vu16 *)0x0400000a & 0x1f00) >> 8;
    u32 a = (*(vu32 *)0x04000000 & 0x38000000) >> 27;
    return 0x06000000 + (a << 16) + (b << 11);
}
