#include "battle_slot.h"
extern BattleSlot *Unit_GetProperty(u32 unitAddress, s32 propertyId);
void Unit_ResetEquipmentRecoveryUse(u32 unitAddress)
{
    Unit_GetProperty(unitAddress, 1)->flags &= ~0x8000;
}
