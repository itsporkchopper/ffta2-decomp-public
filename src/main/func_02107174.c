#include "types.h"

extern s32 func_02106e44(u32);

u32 func_02107174(u32 a, u32 b, u32 c)
{
    if (func_02106e44(a) == 0) return 1;
    if (c == 0) return 3;
    if (b == c) return 2;
    return 0;
}
