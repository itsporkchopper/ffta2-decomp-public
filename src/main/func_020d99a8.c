#include "types.h"
extern s32 func_020bb9e0(s32, s32, u32 *, s32);
extern u32 func_020b4e18(u32, s32);
extern void func_020110d0(u32 *, s32, s32, void *, s32);
extern s32 func_020d9974();
static inline BOOL fl(u32 e)
{
    return (func_020b4e18(e, 8) & 1) != 0;
}
#pragma opt_lifetimes off
s32 func_020d99a8(u32 *a, s32 b)
{
    s32 n;
    s32 i;
    n = func_020bb9e0(5, 0, a, b);
    if (n == 0) return 0;
    i = 0;
    goto c1;
b1:
    if (fl(a[i])) a[i] = 0;
    i++;
c1:
    if (i < n) goto b1;
    i = 0;
    func_020110d0(a, n, 4, func_020d9974, 0);
    goto c2;
b2:
    if (a[i] == 0) { n = i + 1; goto out; }
    i++;
c2:
    if (i < n) goto b2;
out:
    return n;
}
