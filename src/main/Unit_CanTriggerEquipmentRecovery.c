#include "types.h"
extern s32 Unit_EquipmentArrayContainsId(u32 unitAddress, s32 itemId);
extern u32 Unit_GetProperty(u32 unitAddress, s32 propertyId);
extern u32 BattleSlot_GetProperty(u32 battleSlotAddress, s32 propertyId);
static inline BOOL fl(u32 unitAddress)
{
    return (BattleSlot_GetProperty(Unit_GetProperty(unitAddress, 1), 0x38) & 0x8000) != 0;
}
BOOL Unit_CanTriggerEquipmentRecovery(u32 unitAddress)
{
    if (Unit_EquipmentArrayContainsId(unitAddress, 0x189) != 0) {
        if (!fl(unitAddress)) return 1;
    }
    return 0;
}
