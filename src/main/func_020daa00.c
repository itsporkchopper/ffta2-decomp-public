#include "types.h"

#pragma opt_lifetimes off

extern void func_020850f8(u32, s32 *, s32 *);
extern u32 func_02085498(u32, s32);

u8 func_020daa00(u16 id, s32 n)
{
    s32 i;
    u32 mx;
    s32 a, b;
    u32 v;

    i = mx = 0;
    goto cond;
body:
    func_020850f8(id, &a, &b);
    v = func_02085498(id, b);
    if (v > mx) mx = v;
    i++;
    id = id + 1;
cond:
    if (i < n) goto body;
    mx = (u16)(mx + 12);
    if (mx > 0xff) mx = 0xff;
    return mx;
}
