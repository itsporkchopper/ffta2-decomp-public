#include "types.h"

extern u32 Rand_NextU32(s32 x);

u8 func_020b8d64(s32 a, u32 b)
{
    u32 r;
    if (b & 1) {
        if (b & 2) {
            a++;
        } else {
            r = Rand_NextU32(0) % 3;
            if (r == 0) {
                a++;
            } else if (r == 2) {
                a--;
            }
        }
    }
    if (a > 99) {
        a = 99;
    }
    if (a < 1) {
        a = 1;
    }
    return a;
}
