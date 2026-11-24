#include "types.h"

void *G2S_GetBG3ScrPtr(void)
{
    u32 mode = *(vu32 *)0x4001000 & 7;
    u32 cnt = *(vu16 *)0x400100e;
    u32 scr = (cnt & 0x1f00) >> 8;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        return (void *)(0x6200000 + (scr << 11));
    case 3:
    case 4:
    case 5:
        if (cnt & 0x80) {
            return (void *)(0x6200000 + (scr << 14));
        }
        return (void *)(0x6200000 + (scr << 11));
    case 6:
        return 0;
    default:
        return 0;
    }
}
