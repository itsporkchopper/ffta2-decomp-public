#include "types.h"

s32 func_020050cc(u32 *out)
{
    if (*(vu32 *)0x4000600 & 0x4000) {
        return -1;
    }
    *out = (*(vu32 *)0x4000600 & 0x2000) >> 13;
    return 0;
}
