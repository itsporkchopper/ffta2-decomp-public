#include "item_data.h"

ExtendedItemRecord *SystemData_GetExtendedItemRecord(s32 idx)
{
    ExtendedItemRecord *t = SystemData_GetTable(SYSTEM_DATA_EXTENDED_ITEM);
    if (t == 0) {
        return 0;
    }
    if (idx < 431) {
        idx = 431;
    } else if (idx > 634) {
        idx = 634;
    }
    return &t[idx - 431];
}
