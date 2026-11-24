#include "types.h"
u32 G2S_GetBG2ScrPtr(void) {
    u32 mode = *(vu32 *)0x04001000 & 7;
    u32 bg0 = *(vu16 *)0x0400100c;
    u32 b;
    b = (bg0 & 0x1f00) >> 8;
    switch (mode) {
    case 0: case 1: case 2: case 3: case 4:
        return 0x06200000 + (b << 11);
    case 5:
        if (bg0 & 0x80) return 0x06200000 + (b << 14);
        return 0x06200000 + (b << 11);
    case 6:
        return 0;
    default:
        return 0;
    }
}
