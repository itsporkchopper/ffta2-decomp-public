#include "types.h"

void *func_020047e8(void)
{
    u32 mode = *(vu32 *)0x4000000 & 7;
    u32 cnt = *(vu16 *)0x400000e;
    u32 base = ((*(vu32 *)0x4000000 & 0x38000000) >> 27) << 16;
    u32 scr = (cnt & 0x1f00) >> 8;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        return (void *)(0x6000000 + base + (scr << 11));
    case 3:
    case 4:
    case 5:
        if (cnt & 0x80) {
            return (void *)(0x6000000 + (scr << 14));
        }
        return (void *)(0x6000000 + base + (scr << 11));
    case 6:
        return 0;
    default:
        return 0;
    }
}
