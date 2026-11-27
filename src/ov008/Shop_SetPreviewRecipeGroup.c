#include "types.h"

typedef struct {
    u8 pad0[6];
    u16 f6;
    u8 pad8[2];
    u8 arr[6];
    u8 f10;
    u8 f11;
    u8 pad12[0x3b];
    u8 flag0 : 1;
} S;

typedef struct {
    u16 f0, f2, f4;
} R;

extern S gShopRecipePreviewSelection;
extern u8 gShopPreviewIngredientDisplayCodes[];

extern R *Shop_GetRecipeGroupData(void);
extern u32 ItemRecipe_GetData(u16 v);
extern void Shop_SortRecipeIngredientIds(u16 *out, u32 v);
extern u8 *SystemData_GetExtendedItemRecord(u32 v);

void Shop_SetPreviewRecipeGroup(u32 a)
{
    R *r = Shop_GetRecipeGroupData();
    u16 buf[4];
    s32 i;
    if (a == 0 || r == 0 || gShopRecipePreviewSelection.f10 == 1) {
        return;
    }
    gShopRecipePreviewSelection.flag0 = 1;
    gShopRecipePreviewSelection.f6 = a;
    Shop_SortRecipeIngredientIds(buf, ItemRecipe_GetData(r->f4));
    i = gShopRecipePreviewSelection.f11 = 0;
    goto cond;
body:
    if (buf[i] != 0) {
        u8 *p = SystemData_GetExtendedItemRecord(buf[i]);
        ((volatile u8 *)gShopPreviewIngredientDisplayCodes)[gShopRecipePreviewSelection.f11] = p[4];
        ((volatile S *)&gShopRecipePreviewSelection)->f11++;
    }
    i++;
cond:
    if (i < 3) goto body;
}
