#include "item_data.h"

BOOL ItemData_IsTypeNineteenOrTwenty(s32 itemId)
{
    u32 v = ItemData_GetRecord(itemId)->type;
    BOOL r = 1;
    if (v != ITEM_TYPE_13 && v != ITEM_TYPE_14) r = 0;
    return r != 0;
}
