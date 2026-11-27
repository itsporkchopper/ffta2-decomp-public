#include "types.h"
#pragma opt_common_subs off

typedef struct { u8 pad[3]; u8 unitType; u8 b; u8 c; } UnitTypeRequirementView;

extern u8 *JobLabel_GetUnitTypes(s32 a);
extern UnitTypeRequirementView *SystemData_GetUnitTypeRequirementRecord(s32 i);
extern s32 UnitData_GetProperty(s32 a, s32 b, s32 c);

s32 UnitType_TestJobLabelCompatibility(s32 unitDataGroupId, s32 templateId, s32 unitType, s32 jobLabelId, s32 *out)
{
    u8 *labelUnitTypes;
    UnitTypeRequirementView *requirement;
    u8 candidateUnitType;
    u8 eb;
    s32 i;
    s32 found;

    labelUnitTypes = JobLabel_GetUnitTypes(jobLabelId);
    found = 0;
    if (UnitData_GetProperty(found, unitType, 0x8a) == 0) {
        if (labelUnitTypes[0] == unitType) found = 1;
        if (labelUnitTypes[1] == unitType) found = 1;
        if (labelUnitTypes[2] == unitType) found = 1;
        if (labelUnitTypes[3] == unitType) found = 1;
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
        eb = requirement->b;
        if (eb == 0 && requirement->c == 0) {
            goto hit;
        }
        if (templateId != 0) {
            if (templateId == 0xff || templateId == eb || templateId == requirement->c) {
hit:
                if (labelUnitTypes[0] == candidateUnitType) found = 1;
                if (labelUnitTypes[1] == candidateUnitType) found = 1;
                if (labelUnitTypes[2] == candidateUnitType) found = 1;
                if (labelUnitTypes[3] == candidateUnitType) found = 1;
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
