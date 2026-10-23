#include "types.h"
extern u32 func_020b4e18(s32 a, s32 b);
BOOL func_02062228(s32 a, s32 b)
{
    BOOL x = (func_020b4e18(b, 8) & 1) != 0;
    BOOL y = (func_020b4e18(a, 8) & 1) != 0;
    return y != x;
}
