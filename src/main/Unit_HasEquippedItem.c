#include "types.h"
extern u32 Unit_GetProperty(u8 *o, u32 m);
static inline BOOL z(u8 *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(u8 *unit, u32 m) {
    return (Unit_GetProperty(unit, 8) & m) != 0;
}
#pragma opt_strength_reduction off
BOOL Unit_HasEquippedItem(u8 *unit, u32 id) {
    s32 i;
    u32 equippedItemId;
    if (z(unit) || has(unit, 0x20)) return 0;
    if (id == 0) return 0;
    i = 0;
    goto cond;
body:
    equippedItemId = ((u16 *)(unit + 0x44))[i];
    if (equippedItemId != 0) {
        if (id == equippedItemId) return 1;
    }
    i++;
cond:
    if (i < 5) goto body;
    return 0;
}
