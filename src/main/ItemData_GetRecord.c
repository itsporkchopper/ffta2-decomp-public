#include "item_data.h"

ItemDataRecord *ItemData_GetRecord(s32 idx)
{
    ItemDataRecord *t = SystemData_GetTable(SYSTEM_DATA_ITEM);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 411) {
        idx = 411;
    }
    return &t[idx];
}
