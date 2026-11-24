#include "types.h"

void *G2_GetBG2CharPtr(void)
{
    s32 bgMode = *(vu32 *)0x4000000 & 7;
    u32 bgControl = *(vu16 *)0x400000c;
    if (bgMode < 5 || !(bgControl & 0x80)) {
        return (void *)(0x6000000 + (((*(vu32 *)0x4000000 & 0x7000000) >> 24) << 16) + (((bgControl & 0x3c) >> 2) << 14));
    }
    return 0;
}
