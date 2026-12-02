#include "item_data.h"

s32 ItemMenu_CompareItemRowIndicatorCodeAndId(u16 *leftItemEntry, u16 *rightItemEntry)
{
    u32 leftItemId = *leftItemEntry;
    u32 rightItemId = *rightItemEntry;
    ExtendedItemRecord *leftRecord = SystemData_GetExtendedItemRecord(leftItemId);
    ExtendedItemRecord *rightRecord = SystemData_GetExtendedItemRecord(rightItemId);
    if (leftRecord == 0 || rightRecord == 0) return 0;
    {
        s32 rankDifference = rightRecord->unk_05 - leftRecord->unk_05;
        if (rankDifference == 0) rankDifference = leftItemId - rightItemId;
        return rankDifference;
    }
}
