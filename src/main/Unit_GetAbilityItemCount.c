#include "types.h"
#include "unit.h"

extern u32 Unit_GetProperty(void *unit, s32 k);
extern u16 Ability_GetInventoryItemId(s32 n);
extern s32 Unit_CheckAbilityItemAvailability(void *unit, s32 itemId);
extern s32 Inventory_GetOwnedCount(u32 itemId);

static inline BOOL c1(void *unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
}

static inline BOOL c4(void *unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0;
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
