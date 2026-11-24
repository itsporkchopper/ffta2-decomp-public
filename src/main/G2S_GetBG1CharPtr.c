#include "types.h"

void *G2S_GetBG1CharPtr(void)
{
    u32 cnt = *(vu16 *)0x400100a;
    return (void *)(0x6200000 + (((s32)(cnt & 0x3c) >> 2) << 14));
}
