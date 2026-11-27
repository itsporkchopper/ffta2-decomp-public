#include "types.h"
extern s32 Unit_EquipmentArrayContainsId(u32 o, s32 k);
extern u32 Unit_GetProperty(u32 o, s32 k);
extern u32 BattleSlot_GetProperty(u32 p, s32 k);
static inline BOOL fl(u32 o)
{
    return (BattleSlot_GetProperty(Unit_GetProperty(o, 1), 0x38) & 0x8000) != 0;
}
BOOL Unit_CanTriggerEquipmentRecovery(u32 o)
{
    if (Unit_EquipmentArrayContainsId(o, 0x189) != 0) {
        if (!fl(o)) return 1;
    }
    return 0;
}
