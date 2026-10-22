#include "types.h"

#define HI(x) (*(1 + (s32 *)&(x)))

s32 func_02017a54(double x)
{
    return HI(x) & 0x80000000;
}
