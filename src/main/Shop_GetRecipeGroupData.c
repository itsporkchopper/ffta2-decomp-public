#include "item_data.h"

ShopRecipeGroupData *Shop_GetRecipeGroupData(s32 idx)
{
    ShopRecipeGroupData *t = SystemData_GetTable(SYSTEM_DATA_SHOP_RECIPE_GROUP);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 105) {
        idx = 105;
    }
    return &t[idx];
}
