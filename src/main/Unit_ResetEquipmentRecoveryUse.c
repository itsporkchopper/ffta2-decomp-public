#include "types.h"
typedef struct { u8 pad[0x14]; u32 lo : 15; u32 equipmentRecoveryUsed : 1; } EquipmentRecoveryResetBattleSlotView;
extern EquipmentRecoveryResetBattleSlotView *Unit_GetProperty(u32 unitAddress, s32 propertyId);
void Unit_ResetEquipmentRecoveryUse(u32 unitAddress)
{
    Unit_GetProperty(unitAddress, 1)->equipmentRecoveryUsed = 0;
}
