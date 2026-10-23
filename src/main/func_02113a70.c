#include "types.h"
extern s32 func_02094160(u32 a);
extern s32 func_020b5424(s32 a, s32 b);
s32 func_02113a70(u32 a)
{
    return func_020b5424(func_02094160(a & 0xff), 0x39);
}
