#include "types.h"

typedef struct {
    u16 f0, f2, f4, f6, f8;
    u8 pad_a[6];
    u8 f10;
    u8 f11, f12, f13, f14, f15;
    u8 pad_16[0x2a];
    u16 f40;
    u8 pad_42[6];
    s16 f48, f4a;
    u8 pad_4c;
    u8 flag0 : 1;
} S;

extern S gShopRecipePreviewSelection;
extern u8 gShopPreviewResultTextObjectId[];
extern u8 *gShop;

extern void Bg_SetSubScroll(u32 a, u32 b, s32 c);
extern void Obj_DestroyById(void *p);

void Shop_UpdateSubDisplayPreviewScroll(void)
{
    if (gShopRecipePreviewSelection.f4a != 0) {
        gShopRecipePreviewSelection.flag0 = 1;
    }
    gShopRecipePreviewSelection.f48 = gShopRecipePreviewSelection.f48 + gShopRecipePreviewSelection.f4a;
    Bg_SetSubScroll(3, 0, -gShopRecipePreviewSelection.f48);
    if (gShopRecipePreviewSelection.f48 < 0) {
        gShopRecipePreviewSelection.f48 = 0;
        gShopRecipePreviewSelection.f4a = 0;
        Bg_SetSubScroll(3, 0, -gShopRecipePreviewSelection.f48);
    } else if (gShopRecipePreviewSelection.f48 > 0x30) {
        gShopRecipePreviewSelection.f48 = 0x30;
        gShopRecipePreviewSelection.f4a = 0;
        gShopRecipePreviewSelection.f10 = 0;
        Bg_SetSubScroll(3, 0, -gShopRecipePreviewSelection.f48);
        Obj_DestroyById(gShopPreviewResultTextObjectId);
        gShopRecipePreviewSelection.f40 = 0;
        gShopRecipePreviewSelection.f8 = 0;
        gShopRecipePreviewSelection.f13 = 0;
        *(u16 *)(gShop + 0x18ba) = 0;
    }
    gShopRecipePreviewSelection.f15++;
    if (gShopRecipePreviewSelection.f15 % 12 == 0) {
        gShopRecipePreviewSelection.flag0 = 1;
        if (gShopRecipePreviewSelection.f15 >= 0x24) {
            gShopRecipePreviewSelection.f15 = 0;
        }
    }
}
