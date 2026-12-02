#include "unit_data.h"

UnitTypeRequirementRecord *SystemData_GetUnitTypeRequirementRecord(s32 idx)
{
    UnitTypeRequirementRecord *t = SystemData_GetTable(SYSTEM_DATA_UNIT_TYPE_REQUIREMENT);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 65) {
        idx = 65;
    }
    return &t[idx];
}
