#include "item_data.h"

BOOL ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(s32 itemId)
{
    switch (ItemData_GetRecord(itemId)->type) {
    case ITEM_TYPE_0F: case ITEM_TYPE_10: case ITEM_TYPE_11:
    case ITEM_TYPE_13: case ITEM_TYPE_14: case ITEM_TYPE_18:
        return 1;
    case ITEM_TYPE_12: case ITEM_TYPE_15: case ITEM_TYPE_16: case ITEM_TYPE_17:
    default:
        return 0;
    }
}
