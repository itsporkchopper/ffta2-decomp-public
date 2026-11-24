#include "types.h"
extern u32 func_020b4e18(u32 o, s32 k);
extern s32 BitArray_Set(u32 a, s32 b, s32 c);
s32 func_02062f00(u32 o, s32 b, s32 c)
{
    return BitArray_Set(func_020b4e18(o, 0x27), b, c);
}
