#include "types.h"

u32 FX_ModS32(u32 dividend, u32 divisor)
{
    *(volatile u16 *)0x04000280 = 0;
    *(volatile u32 *)0x04000290 = dividend;
    *(volatile u64 *)0x04000298 = (u64)divisor;
    while (*(volatile u16 *)0x04000280 & 0x8000) {
    }
    return *(volatile u32 *)0x040002a8;
}
