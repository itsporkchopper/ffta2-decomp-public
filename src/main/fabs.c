#include "types.h"

#define HI(x) (*(1 + (s32 *)&(x)))

double fabs(double x)
{
    HI(x) &= 0x7fffffff;
    return x;
}
