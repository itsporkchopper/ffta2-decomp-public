#include "types.h"

typedef struct {
    u16 h[3];
    u16 f6;
    u16 f8;
    u8 pad_a[3];
    u8 fd[3];
    u8 f10, f11;
    u8 f12;
    u8 f13;
    u8 f14;
    u8 pad_15[0x38];
    u8 flag0 : 1;
    u8 flag1 : 1;
} S;

typedef struct {
    u16 id;
    u8 n;
    u8 pad;
} E;

typedef struct {
    u32 hdr;
    E e[10];
} R;

extern S gShopRecipePreviewSelection;
extern u32 gShopPreviewGroupLabelObjectIds[];
extern u16 gShopPreviewTextMessageIdCache[];
extern s16 gShopPreviewGroupLabelRightX[];
extern s16 gShopPreviewTextAndIndicatorLayoutParams[];
extern u8 *gShop;
extern u8 gShopPreviewIngredientMatchMasks[];
extern u8 gShopPreviewResultTextObjectId[];
extern u8 gShopPreviewResultMessageIdCache[];

extern R *Shop_GetRecipeGroupData(u32 v);
extern u16 *ItemRecipe_GetData(s32 v);
extern void Sound_PlayMenuHenseiEffect(u32 v);
extern void Sound_PlayMenuEffect(u32 v);
extern void Sound_PlayMenuExtEffect(u32 v);
extern void func_0210cdcc(u32 a, u32 b, u32 c);
extern void MenuText_UpdateCachedMessage(void *a, u32 b, s32 c, s32 d, u32 e, void *f, u32 g);
extern void Shop_QueueSubBgItemIcon(u32 a, u32 b);
extern void Shop_SortRecipeIngredientIds(u16 *out, u16 *v);
extern void Shop_QueueSubObjItemIcon(u32 v);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 ItemMenu_GetItemListingFlag(u32 v);
extern u32 Inventory_GetOwnedCount(u32 v);

#define FILL(k) \
    if (r->e[k].id != 0) { \
        ids[k] = r->e[k].id; \
        vals[k] = ItemRecipe_GetData(ids[k]); \
        cnt[k] = r->e[k].n; \
    }

#pragma opt_strength_reduction off
void Shop_SetPreviewIngredient(u32 a0, u32 a1)
{
    /*DECL-START*/
    R *r;
    u32 idx;
    u32 id;
    s32 i;
    s32 j;
    u32 v;
    /*DECL-END*/
    u16 *vals[10];
    u8 cnt[10];
    u16 ids[10];
    u16 buf[3];

    r = Shop_GetRecipeGroupData(gShopRecipePreviewSelection.f6);
    idx = gShopRecipePreviewSelection.f12;
    id = gShopRecipePreviewSelection.h[idx];
    if (a1 == 0) {
        if (id != 0) {
            Sound_PlayMenuHenseiEffect(1);
            func_0210cdcc(a0, id, 0);
        } else {
            Sound_PlayMenuEffect(10);
        }
    } else {
        Sound_PlayMenuHenseiEffect(0);
        if (id != 0) {
            func_0210cdcc(a0, id, 0);
        }
        func_0210cdcc(a0, a1, 1);
    }
    gShopRecipePreviewSelection.flag0 = 1;
    MenuText_UpdateCachedMessage(&gShopPreviewGroupLabelObjectIds[idx + 3], (u16)(a1 + 0x2af8), gShopPreviewGroupLabelRightX[7], gShopPreviewTextAndIndicatorLayoutParams[idx], 1, &gShopPreviewTextMessageIdCache[idx + 3], 0);
    Shop_QueueSubBgItemIcon(idx, a1);
    gShopRecipePreviewSelection.h[idx] = a1;
    MI_CpuFill8(vals, 0, 0x28);
    MI_CpuFill8(ids, 0, 0x14);
    MI_CpuFill8(cnt, 0, 0xa);
    FILL(0)
    FILL(1)
    FILL(2)
    FILL(3)
    FILL(4)
    FILL(5)
    FILL(6)
    FILL(7)
    FILL(8)
    FILL(9)
    ((volatile u8 *)gShopPreviewIngredientMatchMasks)[idx] = 0;
    ((volatile S *)&gShopRecipePreviewSelection)->f8 = 0;
    *(u16 *)(gShop + 0x18ba) = gShopRecipePreviewSelection.f13 = 0;
    gShopRecipePreviewSelection.flag1 = 0;
    gShopRecipePreviewSelection.f14 = 0;
    i = 0;
    goto cond;
body:
    {
        if (vals[i] == 0) goto next;
        if (ItemMenu_GetItemListingFlag(ids[i]) != 0) goto next;
        Shop_SortRecipeIngredientIds(buf, vals[i]);
        if (buf[idx] == gShopRecipePreviewSelection.h[idx]) {
            gShopPreviewIngredientMatchMasks[idx] |= 1 << (cnt[i] - 1);
        }
        j = 0;
        goto jc;
    jb:
        if (buf[j] != 0 && buf[j] != gShopRecipePreviewSelection.h[j]) goto jd;
        j++;
    jc:
        if (j < 3) goto jb;
    jd:
        if (j < 3) {
            if (gShopRecipePreviewSelection.h[0] == 0 && gShopRecipePreviewSelection.h[1] == 0 && gShopRecipePreviewSelection.h[2] == 0) goto next;
            if (gShopRecipePreviewSelection.h[0] != 0 && gShopRecipePreviewSelection.h[0] != buf[0]) goto next;
            if (gShopRecipePreviewSelection.h[1] != 0 && gShopRecipePreviewSelection.h[1] != buf[1]) goto next;
            if (gShopRecipePreviewSelection.h[2] != 0 && gShopRecipePreviewSelection.h[2] != buf[2]) goto next;
            gShopRecipePreviewSelection.flag1 = 1;
            gShopRecipePreviewSelection.f14 |= 1 << (cnt[i] - 1);
        } else {
            gShopRecipePreviewSelection.flag1 = 1;
            gShopRecipePreviewSelection.f14 = 1 << (cnt[i] - 1);
            gShopRecipePreviewSelection.f8 = ids[i];
            gShopRecipePreviewSelection.f13 = cnt[i];
            *(u16 *)(gShop + 0x18ba) = ids[i];
            Sound_PlayMenuExtEffect(0x1b);
        }
    }
next:
    i++;
cond:
    if (i < 10) goto body;
    if (gShopRecipePreviewSelection.f8 == 0) {
        v = (u16)(gShopRecipePreviewSelection.f6 + 0x5dc0);
    } else if (Inventory_GetOwnedCount(gShopRecipePreviewSelection.f8) == 0) {
        v = 0x4662;
    } else {
        v = (u16)(gShopRecipePreviewSelection.f8 + 0x2af8);
    }
    MenuText_UpdateCachedMessage(gShopPreviewResultTextObjectId, v, gShopPreviewGroupLabelRightX[0xb], gShopPreviewGroupLabelRightX[0xc], 3, gShopPreviewResultMessageIdCache, 0);
    Shop_QueueSubObjItemIcon(gShopRecipePreviewSelection.f8);
}
#pragma opt_strength_reduction reset
