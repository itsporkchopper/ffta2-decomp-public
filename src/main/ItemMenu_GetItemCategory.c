#include "item_data.h"

u32 ItemMenu_GetItemCategory(u32 itemId)
{
    ItemDataRecord *itemData;
    u32 itemType;
    s32 itemIdInRange;
    if (itemId != 0 && itemId < 0x19c) itemIdInRange = 1; else itemIdInRange = 0;
    if (itemIdInRange != 0) {
        itemData = ItemData_GetRecord(itemId);
    } else {
        if (itemId >= 0x19c && itemId < 0x1af) itemIdInRange = 1; else itemIdInRange = 0;
        if (itemIdInRange != 0) return 7;
        return 9;
    }
    if (itemData->flags.bits.flag08 == 1 || itemData->flags.bits.flag09 == 1) return 0;
    if (itemData->flags.bits.flag10 == 1 || itemData->flags.bits.flag12 == 1) return 1;
    if (itemData->flags.bits.flag11 == 1 || itemData->flags.bits.flag07 == 1) return 2;
    itemType = itemData->type;
    if (itemType != ITEM_TYPE_1B && itemType != ITEM_TYPE_1C && itemType != ITEM_TYPE_1D) goto n1;
    return 3;
n1:
    if (itemType != ITEM_TYPE_1E && itemType != ITEM_TYPE_1F && itemType != ITEM_TYPE_20) goto n2;
    return 4;
n2:
    if (itemType == ITEM_TYPE_1A) return 5;
    return 6;
}
