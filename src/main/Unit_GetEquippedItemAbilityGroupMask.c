#include "item_data.h"
#include "unit.h"
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(Unit *unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
#pragma opt_strength_reduction off
u32 Unit_GetEquippedItemAbilityGroupMask(Unit *unit) {
    s32 i;
    u32 mask;
    u32 itemId;
    u32 itemValue12;
    mask = 0;
    if (z(unit) || has(unit, 0x20)) return 0;
    i = 0;
    goto cond;
body:
    itemId = unit->equippedItemIds[i];
    if (itemId != 0) {
        itemValue12 = ItemData_GetRecord(itemId)->unk_12;
        if (itemValue12 >= 0x45 && itemValue12 <= 0x51) mask |= (u16)(1 << (itemValue12 - 0x45));
    }
    i++;
cond:
    if (i < 5) goto body;
    return mask;
}
