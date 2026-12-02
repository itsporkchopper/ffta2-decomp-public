#include "types.h"

void G3X_SetFog(u32 on, u32 fogMode, u32 fogShift, u16 fogOffset)
{
    if (on) {
        *(vu16 *)0x400035c = fogOffset;
        *(vu16 *)0x4000060 = (*(vu16 *)0x4000060 & ~0x3f40) | ((fogShift << 8) | (fogMode << 6) | 0x80);
    } else {
        *(vu16 *)0x4000060 &= 0xcf7f;
    }
}
