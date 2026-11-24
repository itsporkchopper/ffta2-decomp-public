#include "types.h"

static inline u32 getbase(void)
{
    return (*(vu32 *)0x4000000 & 0x7000000) >> 24;
}

void *G2_GetBG1CharPtr(void)
{
    s32 cnt = *(vu16 *)0x400000a;
    return (void *)(0x6000000 + (getbase() << 16) + (((cnt & 0x3c) >> 2) << 14));
}
