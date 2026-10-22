#include "types.h"

extern s32 func_02017a68(double);
extern double func_02016aec(double, double);

#define HI(x) (*(1 + (s32 *)&(x)))
#define LO(x) (*(s32 *)&(x))

#define HUGE_VAL_ 1.0e300
#define TINY_VAL_ 1.0e-300

double func_02016db0(double x, s32 n)
{
    s32 k, hx, lx;

    if (func_02017a68(x) <= 2 || 0.0 == x) {
        return x;
    }
    hx = HI(x);
    lx = LO(x);
    k = (hx & 0x7ff00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7fffffff)) == 0) {
            return x;
        }
        x *= 18014398509481984.0;
        hx = HI(x);
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < -50000) {
            return TINY_VAL_ * x;
        }
    }
    if (k == 0x7ff) {
        return x + x;
    }
    k = k + n;
    if (k > 0x7fe) {
        return HUGE_VAL_ * func_02016aec(HUGE_VAL_, x);
    }
    if (k > 0) {
        HI(x) = (hx & 0x800fffff) | (k << 20);
        return x;
    }
    if (k <= -54) {
        if (n > 50000) {
            return HUGE_VAL_ * func_02016aec(HUGE_VAL_, x);
        } else {
            return TINY_VAL_ * func_02016aec(TINY_VAL_, x);
        }
    }
    k += 54;
    HI(x) = (hx & 0x800fffff) | (k << 20);
    return 5.551115123125783e-17 * x;
}
