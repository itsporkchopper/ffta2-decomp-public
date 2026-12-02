#include "types.h"

extern u32 Unit_GetProperty(void *unit, s32 k);
extern s32 Unit_GetBattleSlotProperty(void *unit, s32 k);
extern s32 Unit_GetEventTemplateProperty(void *unit, s32 k);
extern u16 Ability_GetInventoryItemId(s32 n);

static inline BOOL isz(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

s32 Unit_CheckAbilityItemAvailability(void *unit, s32 itemId)
{
    s32 k;

    if (isz(unit)) {
        return 0;
    }
    if (Unit_GetBattleSlotProperty(unit, 0x3f) == 0) {
        return 1;
    }
    k = 10;
    goto cond;
body:
    if (itemId == Ability_GetInventoryItemId(Unit_GetEventTemplateProperty(unit, k))) {
        return 1;
    }
    k++;
cond:
    if (k <= 0x13) goto body;
    return 0;
}
