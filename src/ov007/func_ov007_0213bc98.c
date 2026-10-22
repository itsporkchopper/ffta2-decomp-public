#include "types.h"

u32 func_ov007_0213bc98(u8 *a)
{
    s16 *p;
    u32 r;
    if (a == 0) {
        return 0;
    }
    p = *(s16 **)(a + 0x3f0);
    if (p == 0) {
        return 0;
    }
    if (p != 0) {
        r = p[0x9e / 2] * (p[0xa6 / 2] + p[0xa4 / 2]) + (p[0xa8 / 2] + p[0xa2 / 2]);
    }
    return (u8)r;
}
