#include "types.h"

extern s32 (*const data_0211b8e0[])();

s32 func_02113414(s32 a, s32 b, s32 c, s32 d)
{
    s32 i;
    if (a < 0) i = 0;
    else {
        i = a;
        if (i > 0x23) i = 0x23;
    }
    return data_0211b8e0[i](b, c, d);
}
