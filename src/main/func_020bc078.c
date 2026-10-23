#include "types.h"
extern u8 *func_020bd280(void);
extern u32 func_020bbf5c(u8 *o, s32 a, s32 b);
#pragma opt_strength_reduction off
BOOL func_020bc078(s32 a, s32 b) {
    u8 *o;
    s32 i;
    s32 r;
    o = func_020bd280();
    r = 0;
    i = 0;
    goto cond;
body:
    if (func_020bbf5c(o, a, b) != 0) r = 1;
    i++;
    o += 0x11c;
cond:
    if (i < 0x18) goto body;
    return r;
}
