#include "types.h"

s32 func_02040040(u8 *a)
{
    return (*(u32 *)(a + 0x144) & 0x1000) != 0;
}
