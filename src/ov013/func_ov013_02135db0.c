#include "types.h"

extern s32 func_ov013_02135ddc(s32 a, s32 b, s32 c);
extern u8 *data_ov013_0213f5c0[];

s32 func_ov013_02135db0(s32 a, s32 b)
{
    s32 r = func_ov013_02135ddc(a, b, 0xf00);
    if (r != 0) return r;
    *(u16 *)(data_ov013_0213f5c0[1] + 0x16) = 0;
    return r;
}
