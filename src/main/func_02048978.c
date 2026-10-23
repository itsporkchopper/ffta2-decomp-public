#include "types.h"
extern u16 func_02048948(u32 c, s32 t);
void func_02048978(u16 *dst, u16 *src, u8 t, u32 n)
{
    u32 i = 0;
    goto cond;
body:
    dst[i] = func_02048948(src[i], t);
    i++;
cond:
    if (i < n) goto body;
}
