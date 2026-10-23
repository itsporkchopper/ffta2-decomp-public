#include "types.h"

s32 func_0208a674(u8 *p, u32 i)
{
    u8 m;
    s32 r;
    if (p == 0) return 0;
    m = 1 << (i & 7);
    r = 1;
    if (!(m & p[i >> 3])) r = 0;
    return r;
}
