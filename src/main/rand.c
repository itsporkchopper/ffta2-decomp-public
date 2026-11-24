#include "types.h"

extern u32 gMslRandState;

u32 rand(void)
{
    gMslRandState = gMslRandState * 0x41c64e6d + 0x3039;
    return (gMslRandState >> 16) & 0x7fff;
}
