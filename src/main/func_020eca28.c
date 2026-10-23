#include "types.h"
extern u8 func_020ec9f8(s32, s32);
s8 func_020eca28(s32 a, s32 b, s32 c, s32 d)
{
    return func_020ec9f8((c - a) << 12, (d - b) << 12);
}
