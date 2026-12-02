#include "item_data.h"
u32 Unit_GetStockRecordItemAtIndex(u32 stockRecordId, u32 b)
{
    UnitStockItemRecord *stockItem = SystemData_GetUnitStockItemRecord(stockRecordId);
    if (stockItem == 0) return 0;
    switch (b) {
    case 0: return stockItem->itemIds[0];
    case 1: return stockItem->itemIds[1];
    case 2: return stockItem->itemIds[2];
    case 3: return stockItem->itemIds[3];
    }
    return 0;
}
