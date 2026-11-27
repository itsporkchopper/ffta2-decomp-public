#include "types.h"

typedef struct {
    u8 pad[0x11];
    u8 f11;
} S;

extern S gShopRecipePreviewSelection;
extern u8 gShopPreviewIngredientDisplayCodes[];
extern u16 gShopPreviewTextMessageIdCache[];
extern u32 gShopPreviewGroupLabelObjectIds[];
extern s16 gShopPreviewGroupLabelRightX[];
extern s16 gShopPreviewIngredientLayoutParams[];

extern s32 Msg_MeasureMaxLineWidth(u32 id, u32 b);
extern void MenuText_UpdateCachedMessage(void *a, u32 b, s32 c, s32 d, u32 e, void *f, u32 g);
extern void Obj_DestroyById(void *p);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Shop_UpdatePreviewIngredientGroupLabels(void)
{
    s32 i;
    u32 id;
    s32 r;
    i = 0;
    goto c1;
b1:
    id = (u16)(gShopPreviewIngredientDisplayCodes[i] + 0x4687);
    r = Msg_MeasureMaxLineWidth(id, 0);
    r = (s16)(gShopPreviewGroupLabelRightX[0] - r);
    MenuText_UpdateCachedMessage(&gShopPreviewGroupLabelObjectIds[i], id, r, gShopPreviewIngredientLayoutParams[i], 1, &gShopPreviewTextMessageIdCache[i], 0);
    i++;
c1:
    if (i < (r = gShopRecipePreviewSelection.f11)) goto b1;
    i = r;
    goto c2;
b2:
    Obj_DestroyById(&gShopPreviewGroupLabelObjectIds[i]);
    gShopPreviewTextMessageIdCache[i] = 0;
    i++;
c2:
    if (i < 3) goto b2;
}
