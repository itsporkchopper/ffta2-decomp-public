#include "battle_slot.h"
extern u32 Unit_GetProperty(void *unit, s32 propertyId);
void Unit_SetSecondBattleRelationPartner(void *unit, void *partnerUnit)
{
    u8 partnerSlotNumber;
    if (partnerUnit == 0) partnerSlotNumber = 0; else partnerSlotNumber = Unit_GetProperty(partnerUnit, 2);
    ((BattleSlot *)Unit_GetProperty(unit, 1))->secondRelationPartner = partnerSlotNumber;
}
