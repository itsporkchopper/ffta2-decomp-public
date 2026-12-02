#include "types.h"
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern u32 Battle_GetUnitBySlotIndex(u8);
u32 Unit_GetReciprocalFlagRelationPartner(u32 a)
{
    u8 r = Unit_GetBattleSlotProperty(a, 0x44);
    if (r == 0)
        return 0;
    return Battle_GetUnitBySlotIndex(r);
}
