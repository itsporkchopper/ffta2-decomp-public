#include "types.h"
extern u32 func_020b4e18(u32 o, s32 k);
extern s32 BitArray_Test(u32 a, s32 k);
s32 func_020635d0(u32 o, s32 k)
{
    return BitArray_Test(func_020b4e18(o, 0x27), k);
}
