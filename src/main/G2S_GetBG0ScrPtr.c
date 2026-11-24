#include "types.h"
u32 G2S_GetBG0ScrPtr(void) {
    s32 b = (*(vu16 *)0x04001008 & 0x1f00) >> 8;
    return 0x06200000 + (b << 11);
}
