#include "ability_data.h"

SystemDataBitRecord *SystemData_GetClampedTable20Record(s32 idx)
{
    SystemDataBitRecord *t = SystemData_GetTable(SYSTEM_DATA_BIT_RECORD);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 208) {
        idx = 208;
    }
    return &t[idx];
}
