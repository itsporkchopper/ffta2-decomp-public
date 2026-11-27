#include "types.h"

typedef struct { u16 v[9]; s8 idx; } T;
extern T gShopRecipePreviewSelection;

u32 Shop_HasSelectedPreviewIngredient(void)
{
    return gShopRecipePreviewSelection.v[gShopRecipePreviewSelection.idx] != 0;
}
