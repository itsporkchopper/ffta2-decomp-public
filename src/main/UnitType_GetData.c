#include "unit_data.h"

UnitTypeData *UnitType_GetData(s32 idx)
{
    UnitTypeData *t = SystemData_GetTable(SYSTEM_DATA_UNIT_TYPE);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 162) {
        idx = 162;
    }
    return &t[idx];
}
