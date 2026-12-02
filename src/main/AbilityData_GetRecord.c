#include "ability_data.h"

AbilityDataRecord *AbilityData_GetRecord(s32 idx)
{
    AbilityDataRecord *t = SystemData_GetTable(SYSTEM_DATA_ABILITY);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 821) {
        idx = 821;
    }
    return &t[idx];
}
