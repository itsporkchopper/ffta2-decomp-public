#include "unit_data.h"
#pragma opt_common_subs off


extern s32 UnitData_GetProperty(s32 templateIndex, s32 unitTypeIndex, s32 propertyId);

s32 UnitType_TestJobLabelCompatibility(s32 unitDataGroupId, s32 templateId, s32 unitType, s32 jobLabelId, s32 *out)
{
    JobLabelUnitTypes *labelUnitTypes;
    UnitTypeRequirementRecord *requirement;
    u8 candidateUnitType;
    u8 firstAllowedTemplateId;
    s32 i;
    s32 found;

    labelUnitTypes = JobLabel_GetUnitTypes(jobLabelId);
    found = 0;
    if (UnitData_GetProperty(found, unitType, 0x8a) == 0) {
        if (labelUnitTypes->unitTypes[0] == unitType) found = 1;
        if (labelUnitTypes->unitTypes[1] == unitType) found = 1;
        if (labelUnitTypes->unitTypes[2] == unitType) found = 1;
        if (labelUnitTypes->unitTypes[3] == unitType) found = 1;
        if (found == 0) {
            goto ret0;
        }
        if (out != 0) {
            *out = 1;
        }
        return found;
    }
    i = found;
    goto cond;
body:
    requirement = SystemData_GetUnitTypeRequirementRecord(i);
    candidateUnitType = requirement->unitType;
    if (unitDataGroupId == UnitData_GetProperty(0, candidateUnitType, 0x5a)) {
        firstAllowedTemplateId = requirement->firstAllowedTemplateId;
        if (firstAllowedTemplateId == 0 && requirement->secondAllowedTemplateId == 0) {
            goto hit;
        }
        if (templateId != 0) {
            if (templateId == 0xff || templateId == firstAllowedTemplateId || templateId == requirement->secondAllowedTemplateId) {
hit:
                if (labelUnitTypes->unitTypes[0] == candidateUnitType) found = 1;
                if (labelUnitTypes->unitTypes[1] == candidateUnitType) found = 1;
                if (labelUnitTypes->unitTypes[2] == candidateUnitType) found = 1;
                if (labelUnitTypes->unitTypes[3] == candidateUnitType) found = 1;
                if (found != 0) {
                    if (candidateUnitType == unitType) {
                        if (out != 0) {
                            *out = 1;
                        }
                    }
                    return found;
                }
            }
        }
    }
    i++;
cond:
    if (i < 0x42) goto body;
ret0:
    return 0;
}
