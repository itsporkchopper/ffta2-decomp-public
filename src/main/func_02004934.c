#include "types.h"

void *func_02004934(void)
{
    s32 cnt = *(vu16 *)0x400000a;
    u32 base = (*(vu32 *)0x4000000 & 0x7000000) >> 24;
    s32 off = (cnt & 0x3c) >> 2;
    return (void *)(0x6000000 + (base << 16) + (off << 14));
}
