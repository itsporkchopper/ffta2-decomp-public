#include "types.h"
extern u16 func_0204839c(u16 c, s32 x);
void func_02048528(u16 *dst, u16 *src, s32 n, s32 x)
{
    s32 i = 0;
    goto cond;
body:
    dst[i] = func_0204839c(src[i], x);
    i++;
cond:
    if (i < n) goto body;
}
