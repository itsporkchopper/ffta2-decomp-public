#include "types.h"
extern u8 *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(u8 *o, u32 m);
static inline BOOL z(u8 *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
#pragma opt_strength_reduction off
s32 UnitRoster_CountUnits(void) {
    u8 *unit;
    s32 i;
    s32 n;
    unit = UnitRoster_GetArray();
    n = 0;
    i = 0;
    goto cond;
body:
    if (!z(unit)) n++;
    i++;
    unit += 0x11c;
cond:
    if (i < 0x18) goto body;
    return n;
}
