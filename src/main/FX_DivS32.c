#include "types.h"

u32 FX_DivS32(u32 numerator, u32 denominator)
{
    *(volatile u16 *)0x04000280 = 0;
    *(volatile u32 *)0x04000290 = numerator;
    *(volatile u64 *)0x04000298 = (u64)denominator;
    while (*(volatile u16 *)0x04000280 & 0x8000) {
    }
    return *(volatile u32 *)0x040002a0;
}
