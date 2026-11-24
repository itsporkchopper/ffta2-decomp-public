#include "types.h"

extern s32 UnitData_GetProperty(s32 a, s32 b, s32 c);
extern s32 AbilityGroup_FindEntryIndexOrZero(s32 a, s32 b);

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
