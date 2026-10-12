#include "types.h"

extern BOOL func_ov004_02134554(s32 a, s32 b);

s32 func_ov004_02134714(s32 a, s32 b)
{
    goto cond;
body:
    if (func_ov004_02134554(a, b)) return b;
    b--;
cond:
    if (b >= 0) goto body;
    return 4;
}
