#include "types.h"
u32 G2_GetBG2ScrPtr(void) {
    u32 mode = *(vu32 *)0x04000000 & 7;
    u32 bg0 = *(vu16 *)0x0400000c;
    u32 a = ((*(vu32 *)0x04000000 & 0x38000000) >> 27) << 16;
    u32 b = (bg0 & 0x1f00) >> 8;
    switch (mode) {
    case 0: case 1: case 2: case 3: case 4:
        return 0x06000000 + a + (b << 11);
    case 5:
        if (bg0 & 0x80) return 0x06000000 + (b << 14);
        return 0x06000000 + a + (b << 11);
    case 6:
        return 0x06000000;
    default:
        return 0;
    }
}
