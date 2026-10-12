#include "types.h"

extern BOOL func_ov004_02134554(s32 a, s32 b);
extern u32 func_0201eb88(u32 a);

s32 func_ov004_0213461c(s32 a, s32 b, u32 c)
{
    s32 i;
    s32 r = 4;
    i = 3;
    goto cond;
body:
    if (func_ov004_02134554(a, i)) {
        if (func_0201eb88(0) % 50 < c) return i;
        r = i;
    }
    i--;
cond:
    if (i >= b) goto body;
    return r;
}
