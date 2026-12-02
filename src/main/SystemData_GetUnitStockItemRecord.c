#include "item_data.h"

UnitStockItemRecord *SystemData_GetUnitStockItemRecord(s32 idx)
{
    UnitStockItemRecord *t = SystemData_GetTable(SYSTEM_DATA_UNIT_STOCK_ITEM);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 120) {
        idx = 120;
    }
    return &t[idx];
}
