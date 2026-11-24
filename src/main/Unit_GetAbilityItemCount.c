#include "types.h"

extern u32 Unit_GetProperty(void *w, s32 k);
extern u16 Ability_GetInventoryItemId(s32 n);
extern s32 Unit_CheckAbilityItemAvailability(void *w, s32 id);
extern u32 Inventory_GetOwnedCount(s32 v);

static inline BOOL c1(void *unit)
{
    return (Unit_GetProperty(unit, 8) & 1) != 0;
}

static inline BOOL c4(void *unit)
{
    return (Unit_GetProperty(unit, 8) & 4) != 0;
}

u32 Unit_GetAbilityItemCount(void *unit, s32 abilityId)
{
    s32 ok = 1;

    if (!c1(unit)) {
        if (!c4(unit)) {
            ok = 0;
        }
    }
    if (ok != 0) {
        return Unit_CheckAbilityItemAvailability(unit, Ability_GetInventoryItemId(abilityId));
    }
    return Inventory_GetOwnedCount(Ability_GetInventoryItemId(abilityId)) & 0xff;
}
