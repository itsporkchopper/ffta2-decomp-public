#include "types.h"

s32 func_02040054(u8 *a)
{
    if (*(u32 *)(a + 0x150) == 0) goto zero;
    if ((*(u32 *)(a + 0x144) & 1) != 0) goto one;
zero:
    return 0;
one:
    return 1;
}
