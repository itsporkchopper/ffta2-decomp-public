#include "types.h"

s32 func_02002bc8(void)
{
    s64 v;
    while (*(volatile u16 *)0x04000280 & 0x8000) {
    }
    v = *(s64 *)0x040002a0;
    return (s32)((v + 0x80000) >> 20);
}
