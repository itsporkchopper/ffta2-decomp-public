#include "types.h"

typedef struct {
    u16 f0, f2, f4, f6, f8;
    u8 pad_a[3];
    u8 fd, fe, ff, f10;
    u8 pad_11[0x29];
    u16 f3a, f3c, f3e;
    u8 pad_40[8];
    s16 f48, f4a;
    u8 pad_4c;
    u8 f4d;
} S;

extern S gShopRecipePreviewSelection;
extern u8 gShopPreviewIngredientSlot0TextObjectId[];
extern u8 gShopPreviewIngredientSlot1TextObjectId[];
extern u8 gShopPreviewIngredientSlot2TextObjectId[];
extern u8 gShopPreviewResultTextObjectId[];
extern u8 gShopPreviewResultMessageIdCache[];
extern s16 gShopPreviewGroupLabelRightX[];

extern void Shop_SetPreviewIngredientSlot(s32 v);
extern void Shop_QueueSubBgIconFallback(u32 v);
extern void Shop_QueueSubObjItemIcon(u32 v);
extern void Obj_DestroyById(void *p);
extern void Bg_SetSubScroll(u32 a, u32 b, s32 c);
extern void MenuText_UpdateCachedMessage(void *a, u32 b, s32 c, s32 d, u32 e, void *f, u32 g);

void Shop_BeginSubDisplayPreviewTransition(u32 mode)
{
#define s (&gShopRecipePreviewSelection)
    if (s->f10 == mode) {
        return;
    }
    if (mode == 0) {
        s->f4a = 8;
        Shop_SetPreviewIngredientSlot(-1);
        s->f0 = 0;
        s->f2 = 0;
        s->f4 = 0;
        Obj_DestroyById(gShopPreviewIngredientSlot0TextObjectId);
        s->f3a = 0;
        Obj_DestroyById(gShopPreviewIngredientSlot1TextObjectId);
        s->f3c = 0;
        Obj_DestroyById(gShopPreviewIngredientSlot2TextObjectId);
        s->f3e = 0;
        Shop_QueueSubBgIconFallback(0);
        Shop_QueueSubBgIconFallback(1);
        Shop_QueueSubBgIconFallback(2);
        s->fd = 0;
        s->fe = 0;
        s->ff = 0;
        s->f8 = 0;
        s->f4d &= ~2;
    } else if (mode == 1) {
        s->f10 = 1;
        s->f48 = 0x30;
        s->f4a = -8;
        Bg_SetSubScroll(3, 0, -s->f48);
        MenuText_UpdateCachedMessage(gShopPreviewResultTextObjectId, (u16)(s->f6 + 0x5dc0), gShopPreviewGroupLabelRightX[0xb], gShopPreviewGroupLabelRightX[0xc], 3, gShopPreviewResultMessageIdCache, 0);
        Shop_QueueSubObjItemIcon(0);
    }
}
