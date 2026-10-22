#include "types.h"

void *func_02011e04(s8 *dst, s8 *src, u32 n)
{
    s8 *d = dst;
    if (n == 0) return dst;
    do {
        *d++ = *src++;
    } while (--n != 0);
    return dst;
}
