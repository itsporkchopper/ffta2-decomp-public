#include "types.h"

u32 gMslRandState = 1;

u32 rand(void)
{
    gMslRandState = gMslRandState * 0x41c64e6d + 0x3039;
    return (gMslRandState >> 16) & 0x7fff;
}
