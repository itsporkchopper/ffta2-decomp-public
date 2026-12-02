#include "battle_slot.h"
extern BOOL Unit_CanTriggerEquipmentRecovery(u32 unit);
extern BattleSlot *Unit_GetProperty(u32 unit, s32 propertyId);
void Unit_RecordEquipmentRecoveryUse(u32 unit)
{
    if (!Unit_CanTriggerEquipmentRecovery(unit)) return;
    Unit_GetProperty(unit, 1)->flags |= 0x8000;
}
