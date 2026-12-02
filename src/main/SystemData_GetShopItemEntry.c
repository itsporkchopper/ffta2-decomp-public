#include "item_data.h"

ShopItemEntry *SystemData_GetShopItemEntry(s32 idx)
{
    ShopItemEntry *t = SystemData_GetTable(SYSTEM_DATA_SHOP_ITEM);
    if (t == 0) {
        return 0;
    }
    if (idx < 412) {
        idx = 412;
    } else if (idx > 430) {
        idx = 430;
    }
    return &t[idx - 412];
}
