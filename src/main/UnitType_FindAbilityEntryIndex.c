#include "types.h"

extern s32 UnitData_GetProperty(s32 templateIndex, s32 unitTypeIndex, s32 propertyId);
extern s32 AbilityGroup_FindEntryIndexOrZero(s32 abilityId, s32 abilityGroupId);

s32 UnitType_FindAbilityEntryIndex(s32 abilityId, s32 unitType)
{
    s32 r = 0;
    u8 abilityGroupId;
    if (unitType == 0) {
        return r;
    }
    if (unitType == 0) {
        return r;
    }
    abilityGroupId = UnitData_GetProperty(r, unitType, 0x7a);
    return AbilityGroup_FindEntryIndexOrZero(abilityId, abilityGroupId);
}
