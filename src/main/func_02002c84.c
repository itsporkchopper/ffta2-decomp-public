#include "types.h"

u32 func_02002c84(u32 a, u32 b)
{
    *(volatile u16 *)0x04000280 = 0;
    *(volatile u32 *)0x04000290 = a;
    *(volatile u64 *)0x04000298 = (u64)b;
    while (*(volatile u16 *)0x04000280 & 0x8000) {
    }
    return *(volatile u32 *)0x040002a0;
}
