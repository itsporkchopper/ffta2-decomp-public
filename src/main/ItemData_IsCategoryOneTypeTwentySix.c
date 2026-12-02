#include "item_data.h"

s32 ItemData_IsCategoryOneTypeTwentySix(u32 itemId)
{
    ItemDataRecord *itemData;
    if (itemId < 1 || itemId > 0x19b) return 0;
    itemData = ItemData_GetRecord(itemId);
    return itemData->equipLocation == ITEM_LOCATION_01 && itemData->type == ITEM_TYPE_1A;
}
