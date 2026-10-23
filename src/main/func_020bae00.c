#include "types.h"
extern u8 *func_020bd280(void);
extern u32 func_020b4e18(u8 *o, u32 m);
static inline BOOL z(u8 *o) {
    return func_020b4e18(o, 6) == 0;
}
#pragma opt_strength_reduction off
u8 *func_020bae00(u32 m, u32 v) {
    u8 *o = func_020bd280();
    s32 i = 0;
    goto cond;
body:
    if (!z(o) && v == func_020b4e18(o, m)) return o;
    i++;
    o += 0x11c;
cond:
    if (i < 0x18) goto body;
    return 0;
}
