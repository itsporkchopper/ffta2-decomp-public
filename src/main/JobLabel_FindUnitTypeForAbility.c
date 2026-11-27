#pragma opt_strength_reduction off
#include "types.h"

extern u8 *JobLabel_GetUnitTypes(s32 a);
extern s32 UnitData_GetProperty(s32 a, s32 b, s32 c);
extern s32 AbilityGroup_FindEntryIndex(s32 a, s32 b);

s32 JobLabel_FindUnitTypeForAbility(s32 abilityId, s32 jobLabelId)
{
    volatile u8 labelUnitTypes[4];
    volatile u8 *labelTypeData;
    s32 i;
    s32 z;
    u8 unitType;
    s32 r;

    labelTypeData = (volatile u8 *)JobLabel_GetUnitTypes(jobLabelId);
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
