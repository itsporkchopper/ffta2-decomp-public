#include "types.h"
extern u32 Unit_GetBattleSlotProperty(void *unit, s32 propertyId);
extern u32 Battle_GetUnitBySlotIndex(u32 slotNumber);
u32 Unit_GetFirstBattleRelationPartner(void *unit)
{
    u8 v = Unit_GetBattleSlotProperty(unit, 0x42);
    if (v == 0) return 0;
    return Battle_GetUnitBySlotIndex(v);
}
