#include "types.h"
extern u32 Rand_NextU32(u32 a);
s32 Rand_GetTernarySign(void)
{
    u32 v = Rand_NextU32(0);
    u32 r = v % 100;
    if ((s32)r > 0x32) return -1;
    if ((s32)r < 0x32) return 1;
    return 0;
}
