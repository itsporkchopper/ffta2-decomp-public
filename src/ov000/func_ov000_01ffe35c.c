#include "types.h"
typedef struct { u64 state; u64 mul; u64 add; } Rng;
extern Rng data_027e12d0;

s32 func_ov000_01ffe35c(s32 n)
{
    u64 x; u64 y;
    if (n == 0) return 0;
    x = data_027e12d0.mul * data_027e12d0.state + data_027e12d0.add;
    data_027e12d0.state = x;
    y = x >> 32;
    y = y >> 20;
    return ((s32)y * n) >> 12;
}
