#include "types.h"
extern u8 *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(u8 *o, u32 m);
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
#pragma opt_strength_reduction off
s32 func_020bacb8(void) {
    u8 *o;
    s32 i;
    s32 n;
    o = UnitRoster_GetArray();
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
