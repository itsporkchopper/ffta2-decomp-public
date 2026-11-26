#include "types.h"
extern u32 gRandLcgState[6];

void func_ov000_01ffe318(s32 seed)
{
    u32 *p = gRandLcgState;
    p[0] = seed;
    p[1] = seed >> 31;
    p[2] = 0x6c078965;
    p[3] = 0x5d588b65;
    p[4] = 0x269ec3;
    p[5] = 0;
}
