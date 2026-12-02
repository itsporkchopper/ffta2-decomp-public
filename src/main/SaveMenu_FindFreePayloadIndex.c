#include "types.h"

#pragma opt_strength_reduction off

s32 SaveMenu_FindFreePayloadIndex(u8 *directoryBlock)
{
    s32 i;
    i = 0;
    goto c;
b:
    if (*(s8 *)(directoryBlock + i * 0x2c + 0x31) != 0) goto d;
    i++;
c:
    if (i < 4) goto b;
d:
    return i;
}
