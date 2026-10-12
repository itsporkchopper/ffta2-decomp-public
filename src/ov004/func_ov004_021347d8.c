#include "types.h"

extern BOOL func_ov004_02134554(s32 a, s32 b);

s32 func_ov004_021347d8(s32 a)
{
    s32 i;
    s32 r = 4;
    i = 0;
    goto cond;
body:
    if (func_ov004_02134554(a, i)) r = i;
    i++;
cond:
    if (i <= 3) goto body;
    return r;
}
