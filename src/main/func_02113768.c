#include "types.h"

extern s32 func_02094160(u32);
extern s32 func_020b4e18(s32, s32);

s32 func_02113768(u32 a)
{
    return func_020b4e18(func_02094160(a & 0xff), 0x1d);
}
