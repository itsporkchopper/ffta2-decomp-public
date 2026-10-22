#include "types.h"

#define HI(x) (*(1 + (s32 *)&(x)))

double func_02016aec(double x, double y)
{
    HI(x) = (HI(x) & 0x7fffffff) | (HI(y) & 0x80000000);
    return x;
}
