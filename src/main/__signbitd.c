#include "types.h"

#define HI(x) (*(1 + (s32 *)&(x)))

s32 __signbitd(double x)
{
    return HI(x) & 0x80000000;
}
