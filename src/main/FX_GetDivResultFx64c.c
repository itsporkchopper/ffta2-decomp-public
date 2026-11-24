#include "types.h"

s64 FX_GetDivResultFx64c(void)
{
    while (*(volatile u16 *)0x04000280 & 0x8000) {
    }
    return *(s64 *)0x040002a0;
}
