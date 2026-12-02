#include "types.h"

extern u32 Unit_GetProperty(void *unit, s32 propertyId);
extern u32 BattleSlot_GetProperty(void *battleSlot, s32 id);

u32 Unit_GetBattleSlotProperty(void *unit, s32 propertyId)
{
    u32 r = 0;

    if (unit != 0) {
        r = Unit_GetProperty(unit, 1);
    }
    return BattleSlot_GetProperty((void *)r, propertyId);
}
