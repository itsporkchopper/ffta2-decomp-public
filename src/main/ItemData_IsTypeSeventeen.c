#include "item_data.h"

BOOL ItemData_IsTypeSeventeen(s32 itemId)
{
    return ItemData_GetRecord(itemId)->type == ITEM_TYPE_11;
}
