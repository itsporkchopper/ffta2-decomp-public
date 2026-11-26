#include "types.h"

typedef struct { u16 h[8]; } T16;
typedef struct { u8 pad[8]; u32 lo : 31; u32 hi : 1; } W;
typedef struct { u8 pad[4]; s16 s4; s16 s6; u16 h8; u16 ha; } P;
typedef struct {
    u8 pad[0x14];
    u8 *f14;
} R;
typedef struct {
    u8 pad[0x24];
    u8 sub24[0x58];
    u8 pad7c[4];
    u32 f80;
    u32 pad84;
    u8 *x88;
    u8 b8c;
    u8 pad8d[3];
    u32 *p90;
    u32 p94;
    u32 h98;
    u32 h9c;
    u32 ha0;
    u32 ha4;
    u32 ha8;
    u32 hac;
    u32 hb0;
    u32 hb4;
    u32 hb8;
    u32 hbc;
    u32 hc0;
    W *wc4;
    u32 hc8;
    u32 hcc;
    u8 subd0[1];
} O;
typedef struct {
    u8 pad[0x19c];
    u8 f19c;
    u8 f19d;
    u8 f19e;
    u8 pad1;
    u8 f1a0[8];
    u8 f1a8[8];
    u8 pad2[0x1d2 - 0x1b0];
    u8 f1d2;
    u8 f1d3;
} Q;
typedef struct { u32 a; Q *p; } G;

extern G gShop;
extern T16 gShopSellItemListTransitions;
extern u8 data_0211e1ec[];

extern u32 func_02107120(void);
extern P *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern u8 *UiElement_FindById(void *, u32);
extern void UiList_SetItemDrawCallback(void *, void *);
extern u32 UiList_GetVisibleRowCount(void *);
extern void *Mem_AllocByCategory(u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 func_020a5278(void *, u32, u32);
extern void func_020b0c04(u32, u32);
extern void UiList_InitHitRects(void *, void *, u32, u32);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiObj_ShowTree(void *);
extern void Sound_PlayMenuEffect(u32);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern void UiList_HandleInput(void *, u32, u32, u32, u32);
extern void Shop_RequestSellItemHelpRefresh(u32);
extern void UiTextPanel_SetGroupOffset(u32, u32, u32);
extern void UiTextPanel_Show(u32, u32, u32, u32);
extern void func_020e0c78(u32, u32);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern void UiTextPanel_HideById(u32);
extern void Mem_FreeAny(void *);
extern void UiTexture_Release(u32);
extern s32 Stub_ReturnZero(void *, u32);
extern s32 Shop_DrawSellItemRow(void);

typedef struct {
    u8 pad[0x9e];
    s16 s9e;
    u8 pad1[2];
    s16 sa2;
    s16 sa4;
    s16 sa6;
    s16 sa8;
} X;

#pragma opt_lifetimes off
s32 Shop_HandleSellItemListMessage(O *o, u32 *msg)
{
    s32 i;
    switch (msg[0]) {
    case 1: {
        P *t;
        u8 *r;
        u8 *x;
        u8 *r4;
        u32 k;
        T16 tbl;
        u32 q = func_02107120();
        if (o == 0) {
            t = 0;
        } else {
            t = UiElements_BuildFromLayout(o->sub24, q, 0xd, o);
        }
        UiObj_SetRect(o, t->s4, t->s6, t->h8, t->ha);
        r = UiElement_FindById(o->sub24, 0x2b);
        o->x88 = *(u8 **)(r + 0x14);
        if (o->x88 != 0) {
            *(u32 *)(o->x88 + 0xc4) |= 0x40;
        }
        UiList_SetItemDrawCallback(o->x88, Shop_DrawSellItemRow);
        x = o->x88;
        if (x != 0) {
            r4 = *(u8 **)(x + 0x7c);
        } else {
            r4 = 0;
        }
        o->h98 = (u32)UiElement_FindById(r4 + 0x24, 0);
        o->h9c = (u32)UiElement_FindById(r4 + 0x24, 0xe);
        o->ha0 = (u32)UiElement_FindById(r4 + 0x24, 0xd);
        o->ha4 = (u32)UiElement_FindById(r4 + 0x24, 5);
        o->ha8 = (u32)UiElement_FindById(r4 + 0x24, 0x11);
        o->hac = (u32)UiElement_FindById(r4 + 0x24, 4);
        o->hb0 = (u32)UiElement_FindById(r4 + 0x24, 0x10);
        o->hb4 = (u32)UiElement_FindById(r4 + 0x24, 9);
        o->hb8 = (u32)UiElement_FindById(r4 + 0x24, 0xa);
        o->hbc = (u32)UiElement_FindById(r4 + 0x24, 0xb);
        o->hc0 = (u32)UiElement_FindById(r4 + 0x24, 0x2c);
        o->wc4 = (W *)UiElement_FindById(r4 + 0x24, 0x17);
        o->hc8 = (u32)UiElement_FindById(r4 + 0x24, 0x21);
        o->hcc = (u32)UiElement_FindById(r4 + 0x24, 0x24);
        o->wc4->hi = 1;
        o->b8c = UiList_GetVisibleRowCount(o->x88);
        o->p90 = Mem_AllocByCategory(o->b8c * 4, 0);
        i = 0;
        goto c1;
    b1:
        o->p90[i] = (u32)Mem_AllocByCategory(0x80, 0);
        MI_CpuFill8((void *)o->p90[i], 0, 0x80);
        i++;
    c1:
        if (i < o->b8c) goto b1;
        o->p94 = func_020a5278(data_0211e1ec, o->b8c, 3);
        func_020b0c04(o->hb0, o->p94);
        UiList_InitHitRects(o->x88, o->subd0, 0xffff, 0);
        if (o->x88 != 0) {
            *(u8 *)(o->x88 + 0xbf) = 0x4a;
        }
        tbl = gShopSellItemListTransitions;
        UiObj_ConfigureTransitions(o, &tbl);
        UiObj_ShowTree(o);
        Sound_PlayMenuEffect(0xc);
        break;
    }
    case 12: {
        u8 *s;
        u32 a, b, c;
        gShop.p->f1d2 = 0;
        gShop.p->f1d3 = 0;
        s = o->x88;
        a = Pad_GetPressed();
        b = Pad_GetRepeat();
        c = Pad_GetHeld();
        UiList_HandleInput(s, a, b, c, Touch_GetFlags());
        break;
    }
    case 8: {
        X *x;
        s32 v;
        Q *p = gShop.p;
        p->f1a0[p->f19e] = p->f19d;
        x = (X *)o->x88;
        if (x == 0) {
            v = 0;
        } else {
            v = x->s9e * x->sa6 + (x->sa8 + x->sa2);
        }
        gShop.p->f1a8[gShop.p->f19e] = v;
        break;
    }
    case 13:
        switch (msg[1]) {
        case 0x8000: {
            X *x = (X *)o->x88;
            s32 v;
            if (x == 0) {
                v = 0;
            } else {
                v = x->s9e * (x->sa6 + x->sa4) + (x->sa8 + x->sa2);
            }
            gShop.p->f19d = v;
            Shop_RequestSellItemHelpRefresh(o->f80);
            Sound_PlayMenuEffect(8);
            break;
        }
        case 0x8001:
            gShop.p->f1d3 = 1;
            break;
        case 0x8002:
            gShop.p->f1d2 = 1;
            break;
        }
        break;
    case 3:
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        UiTextPanel_Show(1, 0x4a, 0x23de, 0);
        func_020e0c78(0x4a, 0);
        break;
    case 5:
        HitRects_Register(o->subd0);
        break;
    case 4:
        HitRects_Unregister(o->subd0);
        UiTextPanel_HideById(0x4a);
        break;
    case 2: {
        i = 0;
        goto c2;
    b2:
        Mem_FreeAny((void *)o->p90[i]);
        i++;
    c2:
        if (i < o->b8c) goto b2;
        Mem_FreeAny(o->p90);
        o->p90 = 0;
        UiTexture_Release(o->p94);
        break;
    }
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}

#pragma opt_lifetimes reset
