#include "types.h"

typedef struct { u8 pad[0x9e]; s16 s9e; u8 pad1[2]; s16 sa2; s16 sa4; s16 sa6; s16 sa8; } X;
typedef struct { u32 a; u32 b; u32 f; } W;
typedef struct { u32 a; u8 *p; } G;
typedef struct {
    u8 pad[0x88];
    X *x88;
    u8 pad1[4];
    u32 *p90;
    u8 pad2[4];
    u32 h98;
    W *w9c;
    W *wa0;
    u32 ha4;
    u32 ha8;
    W *wac;
    u32 hb0;
    W *wb4;
    W *wb8;
    W *wbc;
    W *wc0;
    u32 hc4;
} O;
typedef struct { u8 pad[5]; u8 b5; } Q;

extern G gShop;
extern void UiElement_SetVisibleWithChildren(u32 h, u32 v);
extern void UiText_SetMessage(W *w, u32 a, u32 b);
extern u32 ItemMenu_CanSellItem(u32 a);
extern u32 UiColor_Get(u32 a);
extern void UiText_SetColor(W *w, u32 a);
extern u32 Inventory_GetOwnedCount(u32 a);
extern u32 ItemMenu_GetSellPrice(u32 a);
extern void UiNumber_SetValue(u32 h, u32 a, u32 b);
extern Q *SystemData_GetExtendedItemRecord(u32 a);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(u32 a, u32 b);
extern void UiImage_QueueTextureUpload(u32 h, u32 a, u32 b, u32 c);
extern void UiImage_SetPaletteIndex(u32 h, u32 a);

static inline s32 calc1(X *x)
{
    if (x == 0) {
        return 0;
    }
    return x->s9e * x->sa6 + (x->sa8 + x->sa2);
}

static inline s32 calc2(X *x)
{
    if (x == 0) {
        return 0;
    }
    return x->s9e * (x->sa6 + x->sa4) + (x->sa8 + x->sa2);
}

u32 Shop_DrawSellItemRow(O *o, u32 r1, u32 r2, s32 idx)
{
    u32 v;
    s32 d;
    u32 t;
    u32 u;
    u32 m;

    v = *(u16 *)(gShop.p + 4 + idx * 2);
    d = idx - calc1(o->x88);
    if (idx == calc2(o->x88)) {
        o->w9c->f |= 0x400000;
        o->wa0->f &= ~0x400000;
        UiElement_SetVisibleWithChildren(o->h98, 1);
    } else {
        o->w9c->f &= ~0x400000;
        o->wa0->f |= 0x400000;
        UiElement_SetVisibleWithChildren(o->h98, 0);
    }
    UiText_SetMessage(o->wac, (u16)(v + 0x2af8), 0);
    if (ItemMenu_CanSellItem(v) != 0) {
        o->wac->f &= ~0x8000000;
        UiText_SetColor(o->wac, UiColor_Get(0));
    } else {
        o->wac->f |= 0x8000000;
        UiText_SetColor(o->wac, UiColor_Get(0));
    }
    t = (u8)Inventory_GetOwnedCount(v);
    u = ItemMenu_GetSellPrice(v);
    UiElement_SetVisibleWithChildren(o->hc4, 0);
    UiElement_SetVisibleWithChildren(o->ha8, 1);
    UiElement_SetVisibleWithChildren(o->ha4, 1);
    UiNumber_SetValue(o->ha8, 0, u);
    UiNumber_SetValue(o->ha4, 0, t);
    switch (SystemData_GetExtendedItemRecord(v)->b5) {
    case 0:
    case 1:
    case 2:
    default:
        o->wb4->f &= ~0x400000;
        o->wb8->f &= ~0x400000;
        o->wbc->f &= ~0x400000;
        break;
    case 3:
        o->wb4->f |= 0x400000;
        o->wb8->f &= ~0x400000;
        o->wbc->f &= ~0x400000;
        break;
    case 4:
        o->wb4->f |= 0x400000;
        o->wb8->f |= 0x400000;
        o->wbc->f &= ~0x400000;
        break;
    case 5:
        o->wb4->f |= 0x400000;
        o->wb8->f |= 0x400000;
        o->wbc->f |= 0x400000;
        break;
    }
    m = ItemIcon_CopyTextureAndGetPaletteIndex(o->p90[d], v);
    UiImage_QueueTextureUpload(o->hb0, 0, o->p90[d], 0x80);
    UiImage_SetPaletteIndex(o->hb0, m);
    o->wc0->f &= ~0x400000;
    return 1;
}
