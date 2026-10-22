#include "types.h"

u32 func_0201951c(u32 x)
{
    if ((x & 0x80000000) == 0) {
        s32 sh = 0x9e - (x >> 23);
        if (sh >= 0) {
            return ((x << 8) | 0x80000000) >> sh;
        }
        return 0xffffffff;
    }
    if (0xff000000 >= (x << 1)) return 0;
    return 0xffffffff;
}
