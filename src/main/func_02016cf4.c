#include "types.h"

#define HI(x) (*(1 + (s32 *)&(x)))
#define LO(x) (*(s32 *)&(x))

extern double _dmul(double, double);

double func_02016cf4(double x, s32 *eptr)
{
    s32 hx, ix, lx;

    hx = HI(x);
    ix = 0x7fffffff & hx;
    lx = LO(x);
    *eptr = 0;
    if (ix >= 0x7ff00000 || (ix | lx) == 0) {
        return x;
    }
    if (ix < 0x00100000) {
        x = _dmul(x, 18014398509481984.0);
        hx = HI(x);
        ix = hx & 0x7fffffff;
        *eptr = -54;
    }
    *eptr += (ix >> 20) - 1022;
    hx = (hx & 0x800fffff) | 0x3fe00000;
    HI(x) = hx;
    return x;
}
