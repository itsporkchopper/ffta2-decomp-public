#include "types.h"

u32 func_02002c30(void)
{
    while (*(volatile u16 *)0x040002b0 & 0x8000) {
    }
    return (*(volatile u32 *)0x040002b4 + 0x200) >> 10;
}
