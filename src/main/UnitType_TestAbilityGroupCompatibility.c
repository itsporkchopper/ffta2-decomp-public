#pragma opt_lifetimes off
#include "unit_data.h"


extern s32 UnitData_GetProperty(s32 templateIndex, s32 unitTypeIndex, s32 propertyId);

s32 UnitType_TestAbilityGroupCompatibility(s32 unitDataGroupId, s32 templateId, s32 abilityGroupId)
{
    s32 z;
    UnitTypeRequirementRecord *requirement;
    s32 i;
    u8 unitType;
    s32 defaultAbilityGroupId;

    z = i = 0;
    goto cond;
body:
    requirement = SystemData_GetUnitTypeRequirementRecord(i);
    unitType = requirement->unitType;
    if (unitDataGroupId == UnitData_GetProperty(z, unitType, 0x5a)) {
        if (requirement->firstAllowedTemplateId == 0 && requirement->secondAllowedTemplateId == 0) {
            goto hit;
        }
        if (templateId == 0xff || templateId == requirement->firstAllowedTemplateId || templateId == requirement->secondAllowedTemplateId) {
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
