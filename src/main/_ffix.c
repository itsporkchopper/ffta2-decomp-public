#include "types.h"

s32 _ffix(u32 x)
{
    u32 a = x & 0x7fffffff;
    u32 r;
    s32 sh = 0x9e - (a >> 23);
    if (sh > 0) {
        r = ((a << 8) | 0x80000000) >> sh;
        if ((s32)x < 0) r = -r;
        return r;
    }
    return (~((s32)x >> 31)) + 0x80000000;
}
