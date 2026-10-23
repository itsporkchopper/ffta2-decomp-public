#include "types.h"
extern u8 *func_020bd280(void);
extern u32 func_020b4e18(u8 *o, u32 m);
static inline BOOL z(u8 *o) {
    return func_020b4e18(o, 6) == 0;
}
#pragma opt_strength_reduction off
s32 func_020bacb8(void) {
    u8 *o;
    s32 i;
    s32 n;
    o = func_020bd280();
    n = 0;
    i = 0;
    goto cond;
body:
    if (!z(o)) n++;
    i++;
    o += 0x11c;
cond:
    if (i < 0x18) goto body;
    return n;
}
