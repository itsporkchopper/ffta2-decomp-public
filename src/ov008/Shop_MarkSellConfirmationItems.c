#include "item_data.h"

typedef struct {
    u8 pad[0x1b8];
    u8 bits[0x40];
} P;
typedef struct { u32 a; P *p; } G;
extern G gShop;
extern u32 ItemMenu_GetItemListingFlag(u32 i);

static inline void setb(u8 *b, u32 id)
{
    u32 k = id - 0x1af;
    u8 *c = b + (k >> 3);
    *c = *c | (1 << (k & 7));
}
void Shop_MarkSellConfirmationItems(void)
{
    u16 i;
    ItemRecipeData *recipe;
    i = 0;
    goto cond;
body:
    if (ItemMenu_GetItemListingFlag(i) == 0) {
        recipe = ItemRecipe_GetData(i);
        if (recipe->ingredientIds[0] != 0) setb(gShop.p->bits, recipe->ingredientIds[0]);
        if (recipe->ingredientIds[1] != 0) setb(gShop.p->bits, recipe->ingredientIds[1]);
        if (recipe->ingredientIds[2] != 0) setb(gShop.p->bits, recipe->ingredientIds[2]);
    }
    i++;
cond:
    if (i < 0x19c) goto body;
}
