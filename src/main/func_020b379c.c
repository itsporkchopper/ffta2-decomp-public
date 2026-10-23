#include "types.h"

extern s32 _s32_div_f(s32 a, s32 b);

s32 func_020b379c(u8 *o, s32 n)
{
    s32 d;
    if (o == 0) {
        return 0;
    }
    d = *(s16 *)(o + 0x96);
    return _s32_div_f(n + d - 1, d);
}
