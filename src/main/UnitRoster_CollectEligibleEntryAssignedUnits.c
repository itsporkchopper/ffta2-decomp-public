#include "types.h"
extern u8 *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(u8 *o, u32 m);
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL has(u8 *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
#pragma opt_strength_reduction off
s32 UnitRoster_CollectEligibleEntryAssignedUnits(u32 a, u8 **out, s32 max) {
    u8 *o = UnitRoster_GetArray();
    s32 n = 0;
    s32 i = 0;
    goto cond;
body:
    if (z(o)) goto next;
    if (has(o, 0x20)) goto next;
    if (a != (u16)Unit_GetProperty(o, 0x12)) goto next;
    if (has(o, 4)) goto next;
    if (has(o, 1)) goto next;
    if (out != 0) out[n] = o;
    n++;
    if (n > max) {
        n = max;
        goto end;
    }
next:
    i++;
    o += 0x11c;
cond:
    if (i < 0x18) goto body;
end:
    return n;
}
