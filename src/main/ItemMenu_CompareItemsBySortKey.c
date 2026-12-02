#include "item_data.h"
s32 ItemMenu_CompareItemsBySortKey(u16 *leftItemEntry, u16 *rightItemEntry)
{
    u32 leftItemId = *leftItemEntry;
    u32 rightItemId = *rightItemEntry;
    ItemDataRecord *leftRecord = ItemData_GetRecord(leftItemId);
    ItemDataRecord *rightRecord = ItemData_GetRecord(rightItemId);
    if (leftRecord == 0 || rightRecord == 0) {
        return leftItemId - rightItemId;
    }
    return leftRecord->sortKey - rightRecord->sortKey;
}
