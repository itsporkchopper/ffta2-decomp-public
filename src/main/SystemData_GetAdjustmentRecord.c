#include "item_data.h"

AdjustmentRecord *SystemData_GetAdjustmentRecord(s32 idx)
{
    AdjustmentRecord *t = SystemData_GetTable(SYSTEM_DATA_ADJUSTMENT);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 127) {
        idx = 127;
    }
    return &t[idx];
}
