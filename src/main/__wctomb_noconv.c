#include "types.h"

s32 __wctomb_noconv(u8 *dst, u8 c)
{
    if (dst == 0) return 0;
    *dst = c;
    return 1;
}
