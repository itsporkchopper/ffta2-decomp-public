#include "types.h"

#define HI(x) (*(1 + (s32 *)&(x)))
#define LO(x) (*(u32 *)&(x))

#pragma opt_lifetimes off
double func_02016930(double x)
{
    u32 i;
    s32 i0, j0;
    u32 i1, j;

    i0 = *(volatile s32 *)(1 + (s32 *)&x);
    i1 = *(volatile u32 *)&x;
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        if (j0 < 0) {
            if (1.0e300 + x > 0.0) {
                if (i0 < 0) {
                    i0 = 0x80000000;
                    i1 = 0;
                } else if ((i0 | i1) != 0) {
                    i0 = 0x3ff00000;
                    i1 = 0;
                }
            }
        } else {
            i = 0x000fffff >> j0;
            if (((i0 & i) | i1) == 0) {
                return x;
            }
            if (1.0e300 + x > 0.0) {
                if (i0 > 0) {
                    i0 += 0x00100000 >> j0;
                }
                i0 &= ~i;
                i1 = 0;
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400) {
            return x + x;
        }
        return x;
    } else {
        i = 0xffffffff >> (j0 - 20);
        if ((i1 & i) == 0) {
            return x;
        }
        if (1.0e300 + x > 0.0) {
            if (i0 > 0) {
                if (j0 == 20) {
                    i0 += 1;
                } else {
                    j = i1;
                    i1 += 1 << (52 - j0);
                    if (i1 < j) {
                        i0 += 1;
                    }
                }
            }
            i1 &= ~i;
        }
    }
    HI(x) = i0;
    LO(x) = i1;
    return x;
}
#pragma opt_lifetimes reset
