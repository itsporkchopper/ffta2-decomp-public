#include "item_data.h"

BOOL ItemData_IsNoneOrTypeFourteen(s32 x)
{
    if (x == 0 || ItemData_GetRecord(x)->type == ITEM_TYPE_0E) {
        return 1;
    }
    return 0;
}
