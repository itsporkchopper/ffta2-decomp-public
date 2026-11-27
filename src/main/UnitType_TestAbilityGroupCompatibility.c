#pragma opt_lifetimes off
#include "types.h"

typedef struct { u8 pad[3]; u8 unitType; u8 b; u8 c; } UnitTypeRequirementView;

extern UnitTypeRequirementView *SystemData_GetUnitTypeRequirementRecord(s32 i);
extern s32 UnitData_GetProperty(s32 a, s32 b, s32 c);

s32 UnitType_TestAbilityGroupCompatibility(s32 unitDataGroupId, s32 templateId, s32 abilityGroupId)
{
    s32 z;
    UnitTypeRequirementView *requirement;
    s32 i;
    u8 unitType;
    s32 defaultAbilityGroupId;

    z = i = 0;
    goto cond;
body:
    requirement = SystemData_GetUnitTypeRequirementRecord(i);
    unitType = requirement->unitType;
    if (unitDataGroupId == UnitData_GetProperty(z, unitType, 0x5a)) {
        if (requirement->b == 0 && requirement->c == 0) {
            goto hit;
        }
        if (templateId == 0xff || templateId == requirement->b || templateId == requirement->c) {
            if (templateId != 0) {
hit:
                defaultAbilityGroupId = (u8)UnitData_GetProperty(0, unitType, 0x7a);
                if (defaultAbilityGroupId == abilityGroupId) {
                    return 1;
                }
            }
        }
    }
    i++;
cond:
    if (i < 0x42) goto body;
    return 0;
}
