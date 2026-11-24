#include "types.h"
extern u32 Unit_GetProperty(s32 a, s32 b);
BOOL func_02062228(s32 a, s32 b)
{
    BOOL x = (Unit_GetProperty(b, 8) & 1) != 0;
    BOOL y = (Unit_GetProperty(a, 8) & 1) != 0;
    return y != x;
}
