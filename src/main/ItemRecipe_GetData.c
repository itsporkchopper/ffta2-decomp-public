#include "item_data.h"

ItemRecipeData *ItemRecipe_GetData(s32 idx)
{
    ItemRecipeData *t = SystemData_GetTable(SYSTEM_DATA_ITEM_RECIPE);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 411) {
        idx = 411;
    }
    return &t[idx];
}
