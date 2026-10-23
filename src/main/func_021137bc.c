#include "types.h"

extern s32 func_02094160(u32);
extern s32 func_020b5424(s32, s32);

s32 func_021137bc(u32 a)
{
    return func_020b5424(func_02094160(a & 0xff), 0x31);
}
