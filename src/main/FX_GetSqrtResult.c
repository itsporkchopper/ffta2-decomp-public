#include "types.h"

u32 FX_GetSqrtResult(void)
{
    while (*(volatile u16 *)0x040002b0 & 0x8000) {
    }
    return (*(volatile u32 *)0x040002b4 + 0x200) >> 10;
}
