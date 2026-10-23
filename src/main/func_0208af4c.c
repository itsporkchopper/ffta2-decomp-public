#include "types.h"

extern void func_020835a4(s32, s32, s32, s32);

#pragma opt_common_subs off
s32 func_0208af4c(s32 a, s32 b, s32 c, u32 n, u32 *done)
{
    u32 chunk;
    if (n == 0) return 1;
    chunk = n - *done;
    if (chunk >= 0x40000) chunk = 0x40000;
    func_020835a4(a, b + *done, c + *done, chunk);
    *done += chunk;
    if (*done < n) return 0;
    return 1;
}
#pragma opt_common_subs reset
