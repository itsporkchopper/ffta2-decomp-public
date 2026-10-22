#include "types.h"

void func_02002c5c(s32 a, s32 b)
{
    *(volatile u16 *)0x04000280 = 1;
    *(volatile u32 *)0x04000290 = 0;
    *(volatile u32 *)0x04000294 = a;
    *(volatile u32 *)0x04000298 = b;
    *(volatile u32 *)0x0400029c = 0;
}
