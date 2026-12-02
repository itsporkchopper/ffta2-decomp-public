#include "unit_data.h"

UnitFlagRecord *SystemData_GetUnitFlagRecord(s32 idx)
{
    UnitFlagRecord *t = SystemData_GetTable(SYSTEM_DATA_UNIT_FLAG);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 72) {
        idx = 72;
    }
    return &t[idx];
}
