#include "types.h"
extern u8 *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(u8 *o, u32 m);
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
#pragma opt_strength_reduction off
u8 *func_020bae00(u32 m, u32 v) {
    u8 *o = UnitRoster_GetArray();
    s32 i = 0;
    goto cond;
body:
    if (!z(o) && v == Unit_GetProperty(o, m)) return o;
    i++;
    o += 0x11c;
cond:
    if (i < 0x18) goto body;
    return 0;
}
