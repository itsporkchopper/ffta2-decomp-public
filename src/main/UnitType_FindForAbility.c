#pragma opt_lifetimes off
#include "unit_data.h"


extern s32 UnitData_GetProperty(s32 templateIndex, s32 unitTypeIndex, s32 propertyId);
extern s32 AbilityGroup_FindEntryIndex(s32 abilityGroupId, s32 abilityId);

s32 UnitType_FindForAbility(s32 unitDataGroupId, s32 templateId, s32 abilityId)
{
    s32 z;
    UnitTypeRequirementRecord *requirement;
    s32 i;
    u8 unitType;

    z = i = 0;
    goto cond;
body:
    requirement = SystemData_GetUnitTypeRequirementRecord(i);
    unitType = requirement->unitType;
    if (unitDataGroupId == UnitData_GetProperty(z, unitType, 0x5a)) {
        if (requirement->firstAllowedTemplateId == 0 && requirement->secondAllowedTemplateId == 0) {
            goto hit;
        }
        if (templateId != 0) {
            if (templateId == requirement->firstAllowedTemplateId || templateId == requirement->secondAllowedTemplateId) {
hit:
                if (AbilityGroup_FindEntryIndex((u8)UnitData_GetProperty(0, unitType, 0x7a), abilityId) >= 0) {
                    return unitType;
                }
            }
        }
    }
    i++;
cond:
    if (i < 0x42) goto body;
    return 0xff;
}
