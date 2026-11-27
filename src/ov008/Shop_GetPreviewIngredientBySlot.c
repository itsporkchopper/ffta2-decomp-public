#include "types.h"

extern u16 gShopRecipePreviewSelection[];

u32 Shop_GetPreviewIngredientBySlot(u32 i)
{
    if (i >= 3) {
        return 0;
    }
    return gShopRecipePreviewSelection[i];
}
