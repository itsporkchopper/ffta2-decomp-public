#include "item_data.h"

u32 ItemData_IsCategoryOneExceptTypeTwentySix(u32 itemId)
{
    ItemDataRecord *itemData;
    if (itemId < 1 || itemId > 0x19b) return 0;
    itemData = ItemData_GetRecord(itemId);
    if (itemData->equipLocation == ITEM_LOCATION_01) {
        if (itemData->type != ITEM_TYPE_1A) return 1;
    }
    return 0;
}
