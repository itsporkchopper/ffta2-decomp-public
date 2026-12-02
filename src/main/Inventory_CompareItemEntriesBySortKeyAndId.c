#include "item_data.h"
s32 Inventory_CompareItemEntriesBySortKeyAndId(u16 *leftEntry, u16 *rightEntry)
{
    u32 rightItemId;
    u32 leftItemId;
    s32 comparison;
    leftItemId = *leftEntry;
    rightItemId = *rightEntry;
    comparison = 0;
    if (leftItemId >= 1 && leftItemId <= 0x19b) {
        ItemDataRecord *leftRecord = ItemData_GetRecord(leftItemId);
        ItemDataRecord *rightRecord = ItemData_GetRecord(rightItemId);
        comparison = leftRecord->sortKey - rightRecord->sortKey;
    }
    if (comparison == 0) comparison = leftItemId - rightItemId;
    return comparison;
}
