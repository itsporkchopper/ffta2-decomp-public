#include "types.h"
extern u32 Unit_GetProperty(u32 o, s32 k);
extern s32 func_020635ec(u32 a, u32 b);
s32 func_0206364c(u32 o, u32 b)
{
    return func_020635ec(Unit_GetProperty(o, 0x27), b);
}
