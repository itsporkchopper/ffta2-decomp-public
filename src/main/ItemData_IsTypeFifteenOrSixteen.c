#include "item_data.h"

BOOL ItemData_IsTypeFifteenOrSixteen(s32 itemId)
{
    u16 v = ItemData_GetRecord(itemId)->type;
    s32 f = 1;
    if (v != ITEM_TYPE_0F && v != ITEM_TYPE_10) f = 0;
    return f != 0;
}
