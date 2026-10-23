#include "types.h"
extern void func_0206e880(s32 a, s32 b);
#pragma opt_strength_reduction off
void func_02072a50(s32 *a, s32 n, s32 v)
{
    s32 i;
    i = 0;
    goto cond;
body:
    func_0206e880(a[i], v);
    i++;
cond:
    if (i < n) goto body;
}
