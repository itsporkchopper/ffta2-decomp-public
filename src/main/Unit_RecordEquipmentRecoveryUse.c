#include "types.h"
typedef struct { u8 pad[0x14]; u32 lo : 15; u32 equipmentRecoveryUsed : 1; } EquipmentRecoveryRecordBattleSlotView;
extern BOOL Unit_CanTriggerEquipmentRecovery(u32 unitAddress);
extern EquipmentRecoveryRecordBattleSlotView *Unit_GetProperty(u32 unitAddress, s32 propertyId);
void Unit_RecordEquipmentRecoveryUse(u32 unitAddress)
{
    if (!Unit_CanTriggerEquipmentRecovery(unitAddress)) return;
    Unit_GetProperty(unitAddress, 1)->equipmentRecoveryUsed = 1;
}
