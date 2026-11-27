#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_HasItemClassPermissionOverride(u32);
extern u32 Unit_CheckEquipmentForTemplateAndType(u32, u32, u32, u32, u32, u32, u32);
static inline BOOL z6(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline BOOL m20(u32 unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }
u32 Unit_CheckEquipment(u32 unit, u32 equipment, u32 checkMask, u32 checkSlotIndex)
{
    u32 templateId, unitType, y, abilityId;
    if (z6(unit) || m20(unit)) return 1;
    templateId = Unit_GetProperty(unit, 4);
    unitType = Unit_GetProperty(unit, 6);
    y = Unit_HasItemClassPermissionOverride(unit);
    abilityId = Unit_GetProperty(unit, 0x29);
    return Unit_CheckEquipmentForTemplateAndType(templateId & 0xff, unitType & 0xff, y, (u16)abilityId, equipment, checkMask, checkSlotIndex);
}
