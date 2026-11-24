#include "types.h"

void GXS_SetGraphicsMode(u32 a)
{
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~7) | a;
}
