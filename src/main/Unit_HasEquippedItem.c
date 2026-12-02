#include "unit.h"
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(Unit *unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
#pragma opt_strength_reduction off
BOOL Unit_HasEquippedItem(Unit *unit, u32 itemId) {
    s32 i;
    u32 equippedItemId;
    if (z(unit) || has(unit, 0x20)) return 0;
    if (itemId == 0) return 0;
    i = 0;
    goto cond;
body:
    equippedItemId = unit->equippedItemIds[i];
    if (equippedItemId != 0) {
        if (itemId == equippedItemId) return 1;
    }
    i++;
cond:
    if (i < 5) goto body;
    return 0;
}
