#include "types.h"
extern s32 func_020bb9e0(s32 a, s32 b, u32 *c, s32 d);
extern u32 func_020b5424(u32 a, u32 b);
extern s32 func_02011d18(s32 a);
#pragma opt_lifetimes off
#pragma opt_propagation off
BOOL func_02066b44(u32 a)
{
    u32 self;
    s32 n;
    u32 list[12];
    s32 i;
    s32 x;
    s32 y;
    s32 ox;
    s32 oy;
    u32 o;
    self = a;
    n = func_020bb9e0(5, 0, list, 12);
    x = (u8)func_020b5424(self, 0x2e);
    y = (u8)func_020b5424(self, 0x2f);
    i = 0;
    goto cond;
body:
    o = list[i];
    if (o != self) {
        ox = (u8)func_020b5424(o, 0x2e);
        oy = (u8)func_020b5424(o, 0x2f);
        ox = func_02011d18(ox - x);
        oy = func_02011d18(oy - y);
        if (ox + oy <= 1)
            return 1;
    }
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
