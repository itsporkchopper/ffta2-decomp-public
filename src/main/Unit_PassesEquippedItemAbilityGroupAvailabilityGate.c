#include "types.h"
extern u32 Unit_GetProperty(u8 *unit, u32 propertyId);
extern u32 BattleSlot_GetProperty(u8 *battleSlot, u32 k);
extern u32 Unit_GetEquippedItemAbilityGroupMask(u8 *unit);
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL has(u8 *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
#pragma opt_strength_reduction off
BOOL Unit_PassesEquippedItemAbilityGroupAvailabilityGate(u8 *o) {
    u8 *p;
    u32 m;
    u32 w;
    s32 k;
    if (z(o) || !has(o, 8)) return 0;
    p = (u8 *)Unit_GetProperty(o, 1);
    if (p == 0) return 0;
    if (BattleSlot_GetProperty(p, 0x35) < 0x1e) return 0;
    m = Unit_GetEquippedItemAbilityGroupMask(o);
    w = BattleSlot_GetProperty(p, 0x38);
    k = 0;
    goto cond;
body:
    if (m & (1 << k)) {
        if (!(w & (1 << k))) return 1;
    }
    k++;
cond:
    if (k < 13) goto body;
    return 0;
}
