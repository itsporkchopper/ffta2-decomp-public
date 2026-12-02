#pragma opt_strength_reduction off
#include "unit_data.h"

extern s32 UnitData_GetProperty(s32 templateIndex, s32 unitTypeIndex, s32 propertyId);
extern s32 AbilityGroup_FindEntryIndex(s32 abilityGroupId, s32 abilityId);

s32 JobLabel_FindUnitTypeForAbility(s32 abilityId, s32 jobLabelId)
{
    volatile u8 labelUnitTypes[4];
    volatile u8 *labelTypeData;
    s32 i;
    s32 z;
    u8 unitType;
    s32 r;

    labelTypeData = (volatile u8 *)JobLabel_GetUnitTypes(jobLabelId)->unitTypes;
    labelUnitTypes[0] = labelTypeData[0];
    labelUnitTypes[1] = labelTypeData[1];
    labelUnitTypes[2] = labelTypeData[2];
    labelUnitTypes[3] = labelTypeData[3];
    i = 0;
    z = 0;
    goto cond;
body:
    unitType = ((u8 *)labelUnitTypes)[i];
    r = (u8)UnitData_GetProperty(z, unitType, 0x7a);
    if (r != 0) {
        r = AbilityGroup_FindEntryIndex(r, abilityId);
        if (r >= 0) {
            if (r != 0) {
                return unitType;
            }
        }
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
