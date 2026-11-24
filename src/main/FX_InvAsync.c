#include "types.h"

void FX_InvAsync(u32 a)
{
    *(volatile u16 *)0x04000280 = 1;
    *(volatile u64 *)0x04000290 = (u64)0x1000 << 32;
    *(volatile u64 *)0x04000298 = (u64)a;
}
