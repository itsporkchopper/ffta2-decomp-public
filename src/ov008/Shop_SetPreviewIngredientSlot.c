#include "types.h"

typedef struct {
    u8 pad[0x12];
    u8 f12;
    u8 pad2[0x3a];
    u8 flag0 : 1;
} S;

extern S gShopRecipePreviewSelection;

void Shop_SetPreviewIngredientSlot(u8 v)
{
    gShopRecipePreviewSelection.f12 = v;
    gShopRecipePreviewSelection.flag0 = 1;
}
