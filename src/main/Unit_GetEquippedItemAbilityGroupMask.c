#include "types.h"
extern u32 Unit_GetProperty(u8 *o, u32 m);
extern u8 *ItemData_GetRecord(u32 h);
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL has(u8 *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
#pragma opt_strength_reduction off
u32 Unit_GetEquippedItemAbilityGroupMask(u8 *o) {
    s32 i;
    u32 mask;
    u32 h;
    u32 v;
    mask = 0;
    if (z(o) || has(o, 0x20)) return 0;
    i = 0;
    goto cond;
body:
    h = ((u16 *)(o + 0x44))[i];
    if (h != 0) {
        v = ItemData_GetRecord(h)[0x12];
        if (v >= 0x45 && v <= 0x51) mask |= (u16)(1 << (v - 0x45));
    }
    i++;
cond:
    if (i < 5) goto body;
    return mask;
}
