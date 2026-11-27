#include "types.h"

typedef struct {
    u8 pad[0x9e];
    s16 s9e;
    u8 pad1[2];
    s16 sa2;
    s16 sa4;
    s16 sa6;
    s16 sa8;
} X;
typedef struct {
    u8 pad[0x7c];
    void *f7c;
    void *f80;
    u8 pad1[4];
    X *x88;
} N;
typedef struct {
    u32 mode;
    u16 arr[0xcc];
    u8 f19c;
    u8 f19d;
    u8 f19e;
    u8 f19f;
    u8 pad[0x10];
    u8 f1b0[8];
    u8 bits[0x1d2 - 0x1b8];
    u8 f1d2;
    u8 f1d3;
} Q;
typedef struct {
    u32 a;
    Q *p;
} G;
typedef struct {
    u8 pad[0xc];
    void (*cb)(u32);
} C;

extern G gShop;

extern void *ResourceHeap_Alloc(u32, u32);
extern void ResourceHeap_Free(u32, void *);
extern void MI_CpuFill8(void *, u32, u32);
extern void *UiObj_Create(u32, u32, void *, u32);
extern u32 Shop_CollectSellCategoryItems(void *, u8);
extern void Shop_SetSellCategory(void *, u32);
extern void Shop_MarkSellConfirmationItems(void);
extern void Shop_SelectSellCategory(u32, s32);
extern u32 UiWindow_GetDefaultNumericWindowState(void);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, u32, u32, u32);
extern u32 Inventory_GetOwnedCount(u32);
extern u32 ItemMenu_CanSellItem(u32);
extern u32 ItemMenu_GetSellPrice(u32);
extern void MenuText_ShowModalMessage(void *, void *, u32, u32, u32, u32);
extern void Sound_PlayMenuEffect(u32);
extern void Sound_PlayMenuExtEffect(u32);
extern void UiObj_SetHitTestEnabled(void *, u32);
extern u32 MenuText_OpenMessageWindow(u32, u32, u32, u32);
extern void *Shop_WaitForChoiceConfirmation(void *, u32);
extern u32 Obj_GetStateById(u32);
extern void Obj_DestroyById(u32 *);
extern void ItemMenu_OpenQuantitySelector(u32, s32);
extern void UiTextPanel_SetPaletteFlashEnabledById(u32, u32);
extern void ItemMenu_DismissPanels(u32, u32, void *, void *, void *, void *, u32);
extern u32 ItemMenu_PollQuantitySelectorOpen(void);
extern u32 ItemMenu_PollQuantitySelectorClosed(void);
extern u32 UiTextPanel_GetTouchStateById(u32);
extern u32 ItemMenu_GetQuantityTouchRegion(void);
extern void ItemMenu_RequestQuantitySelectorClose(void);
extern void UiWindow_AdjustDefaultAnimatedNumber(s32);
extern u32 UiWindow_IsDefaultNumberAnimationComplete(void);
extern void Inventory_AdjustQuantity(u32, s32);
extern void ItemMenu_SetQuantity(u32);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern u32 UiObj_TestRegistryAbsence(void *);
extern void Shop_HandleSellCategoryPanelMessage(void);
extern void Shop_HandleSellItemListMessage(void);
extern void Shop_HandleSellItemHelpMessage(void);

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

#pragma opt_lifetimes off
void Shop_RunSellItemList(C *o)
{
    u16 out[0xcc];
    N *a;
    N *b;
    N *c;
    s32 i;
    u32 k;
    u32 v;
    u32 m;
    u32 n;
    s32 t;
    u32 w;
    u32 h;
    u8 x11;
    u8 x10;

    m = 0;
    gShop.p = ResourceHeap_Alloc(4, 0x1d4);
    MI_CpuFill8(gShop.p, m, 0x1d4);
    gShop.p->mode = 0;
    a = UiObj_Create(0, 0x21c, Shop_HandleSellCategoryPanelMessage, 0);
    b = UiObj_Create(0, 0x214, Shop_HandleSellItemListMessage, 0);
    c = UiObj_Create(0, 0x98, Shop_HandleSellItemHelpMessage, 0);
    a->f80 = b;
    b->f7c = a;
    b->f80 = c;
    c->f7c = b;
    i = 7;
    goto lc0;
lb0:
    if (Shop_CollectSellCategoryItems(out, i) != 0) {
        m = (u8)i;
        gShop.p->f1b0[i] = 0;
    } else {
        gShop.p->f1b0[i] = 1;
    }
    i--;
lc0:
    if (i >= 0) goto lb0;
    Shop_SetSellCategory(b, m);
    Shop_MarkSellConfirmationItems();
    k = 1;
    goto lc1;
lb1:
    o->cb(k);
lc1:
    if (UiWindow_GetDefaultNumericWindowState() != 4) goto lb1;
    for (;;) {
        m = Pad_GetPressed();
        n = Pad_GetRepeat();
        k = Touch_GetFlags();
        if (gShop.p->f1d2 != 0) {
            m = 2;
        } else if (gShop.p->f1d3 != 0) {
            m = 1;
        }
        switch (gShop.p->mode) {
        case 0:
            t = -1;
            if (k & 5) {
                if (Touch_GetPos(&x11, &x10) != 0) {
                    t = HitRects_FindAt((u8 *)a + 0xd4, x11, x10, 4);
                    if (t != -1) {
                        m = 0;
                        n = m;
                    }
                }
            }
            if ((m & 1) && gShop.p->f19c != 0) {
                v = gShop.p->arr[gShop.p->f19d];
                Inventory_GetOwnedCount(v);
                if (ItemMenu_CanSellItem(v) == 0) {
                    MenuText_ShowModalMessage(o, b->x88, 0xc35a, 1, 0xb, 0);
                    break;
                }
                Sound_PlayMenuEffect(1);
                {
                    s32 q = v - 0x1af;
                    if (gShop.p->bits[q >> 3] & (1 << (q & 7))) {
                        void *r;
                        UiObj_SetHitTestEnabled(b->x88, 0);
                        h = MenuText_OpenMessageWindow(0xc367, 1, 0, 0);
                        r = Shop_WaitForChoiceConfirmation(o, h);
                        k = 1;
                        goto lc2;
                    lb2:
                        o->cb(k);
                    lc2:
                        if (Obj_GetStateById(h) != 5) goto lb2;
                        Obj_DestroyById(&h);
                        UiObj_SetHitTestEnabled(b->x88, 1);
                        if (r == 0) {
                            break;
                        }
                    }
                }
                gShop.p->mode = 2;
                UiObj_SetHitTestEnabled(b->x88, 0);
                ItemMenu_OpenQuantitySelector(v, calc2(b->x88) - calc1(b->x88));
                gShop.p->f19f = 1;
                break;
            }
            if (m & 2) {
                UiTextPanel_SetPaletteFlashEnabledById(0x4a, 1);
                Sound_PlayMenuEffect(4);
                ItemMenu_DismissPanels(0, 1, o, a, b, c, 0);
                goto done;
            }
            if (t != -1) {
                Shop_SelectSellCategory(1, t);
                Shop_SetSellCategory(b, gShop.p->f19e);
            } else if (n & 0x20) {
                Shop_SelectSellCategory(1, -1);
                Shop_SetSellCategory(b, gShop.p->f19e);
            } else if (n & 0x10) {
                Shop_SelectSellCategory(0, -1);
                Shop_SetSellCategory(b, gShop.p->f19e);
            }
            break;
        case 2:
            if (ItemMenu_PollQuantitySelectorOpen() != 0) {
                gShop.p->mode = 1;
            }
            break;
        case 3:
            if (ItemMenu_PollQuantitySelectorClosed() != 0) {
                UiObj_SetHitTestEnabled(b->x88, 1);
                gShop.p->mode = 0;
            }
            break;
        case 1: {
            u32 cnt;
            Q *q = ((volatile G *)&gShop)->p;
            v = q->arr[q->f19d];
            cnt = ItemMenu_GetSellPrice(v);
            if (k & 2) {
                if (UiTextPanel_GetTouchStateById(0x4a) == 3) {
                    m = 2;
                } else if (ItemMenu_GetQuantityTouchRegion() == 0) {
                    m = 1;
                }
            } else if (k & 0xc) {
                w = ItemMenu_GetQuantityTouchRegion();
                if (w != 0 && w != -1) {
                    if (w == 2) {
                        n = 0x80;
                        if (k & 4) {
                            m = n;
                        }
                    } else if (w == 1) {
                        n = 0x40;
                        if (k & 4) {
                            m = n;
                        }
                    }
                }
            }
            if (m & 1) {
                s32 d;
                gShop.p->mode = 3;
                ItemMenu_RequestQuantitySelectorClose();
                d = -gShop.p->f19f;
                Sound_PlayMenuEffect(1);
                UiWindow_AdjustDefaultAnimatedNumber(cnt * -d);
                m = 1;
                goto lc3;
            lb3:
                o->cb(m);
            lc3:
                if (UiWindow_IsDefaultNumberAnimationComplete() == 0) goto lb3;
                Inventory_AdjustQuantity(v, (s8)d);
                Shop_SetSellCategory(b, gShop.p->f19e);
            } else if (m & 2) {
                ItemMenu_RequestQuantitySelectorClose();
                gShop.p->mode = 3;
                Sound_PlayMenuEffect(4);
            } else {
                u32 ch = 0;
                u8 mx = Inventory_GetOwnedCount(v);
                if (n & 0x40) {
                    ch = 1;
                    if (gShop.p->f19f < mx) {
                        gShop.p->f19f = gShop.p->f19f + 1;
                    } else if (m & 0x40) {
                        gShop.p->f19f = 1;
                    } else {
                        ch = 0;
                    }
                } else if (n & 0x80) {
                    ch = 1;
                    if (gShop.p->f19f > 1) {
                        gShop.p->f19f = gShop.p->f19f - 1;
                    } else if (m & 0x80) {
                        gShop.p->f19f = mx;
                    } else {
                        ch = 0;
                    }
                }
                if (n & 0x10) {
                    s32 g;
                    ch = 1;
                    g = gShop.p->f19f + 10;
                    if (g <= mx) {
                        gShop.p->f19f = g;
                    } else if (gShop.p->f19f != mx) {
                        gShop.p->f19f = mx;
                    } else if (m & 0x10) {
                        gShop.p->f19f = 1;
                    } else {
                        ch = 0;
                    }
                } else if (n & 0x20) {
                    s32 g;
                    ch = 1;
                    g = gShop.p->f19f - 10;
                    if (g >= 1) {
                        gShop.p->f19f = g;
                    } else if (gShop.p->f19f != 1) {
                        gShop.p->f19f = 1;
                    } else if (m & 0x20) {
                        gShop.p->f19f = mx;
                    } else {
                        ch = 0;
                    }
                }
                ItemMenu_SetQuantity(gShop.p->f19f);
                if (ch != 0) {
                    Sound_PlayMenuExtEffect(1);
                }
            }
            break;
        }
        default:
            break;
        }
        o->cb(1);
    }
done:
    UiWindow_RequestDefaultNumericWindowClose();
    k = 1;
    goto lc4;
lb4:
    o->cb(k);
lc4:
    if (UiWindow_GetDefaultNumericWindowState() != 6) goto lb4;
    k = 1;
lw5:
    if (UiObj_TestRegistryAbsence(a) == 0 || UiObj_TestRegistryAbsence(b) == 0 || UiObj_TestRegistryAbsence(c) == 0) {
        o->cb(k);
        goto lw5;
    }
    ResourceHeap_Free(4, gShop.p);
    gShop.p = 0;
}

#pragma opt_lifetimes reset
