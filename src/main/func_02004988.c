#include "types.h"

void *func_02004988(void)
{
    s32 mode = *(vu32 *)0x4000000 & 7;
    u32 cnt = *(vu16 *)0x400000c;
    if (mode < 5 || !(cnt & 0x80)) {
        return (void *)(0x6000000 + (((*(vu32 *)0x4000000 & 0x7000000) >> 24) << 16) + (((cnt & 0x3c) >> 2) << 14));
    }
    return 0;
}
