#include "types.h"

typedef struct {
    u16 h[3];
} S;

extern S gShopRecipePreviewSelection;
extern void Inventory_AdjustQuantity(u32 a, s32 b);

void Shop_RequestSelectedIngredientDecrements(void)
{
    if (gShopRecipePreviewSelection.h[0] != 0) {
        Inventory_AdjustQuantity(gShopRecipePreviewSelection.h[0], -1);
    }
    if (gShopRecipePreviewSelection.h[1] != 0) {
        Inventory_AdjustQuantity(gShopRecipePreviewSelection.h[1], -1);
    }
    if (gShopRecipePreviewSelection.h[2] != 0) {
        Inventory_AdjustQuantity(gShopRecipePreviewSelection.h[2], -1);
    }
}
