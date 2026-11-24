#include "types.h"

void *G2S_GetBG3CharPtr(void)
{
    s32 mode = *(vu32 *)0x4001000 & 7;
    u32 cnt = *(vu16 *)0x400100e;
    if (mode < 3 || (mode < 6 && !(cnt & 0x80))) {
        return (void *)(0x6200000 + (((cnt & 0x3c) >> 2) << 14));
    }
    return 0;
}
