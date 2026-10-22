#include "types.h"

#define HI(x) (*(1 + (s32 *)&(x)))

double func_02016b14(double x)
{
    HI(x) &= 0x7fffffff;
    return x;
}
