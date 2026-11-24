#include "types.h"

s32 __mbtowc_noconv(u16 *dst, u8 *src, s32 n)
{
    if (src == 0) return 0;
    if (n == 0) return -1;
    if (dst != 0) *dst = *src;
    if (*(s8 *)src == 0) return 0;
    return 1;
}
