#include "types.h"
typedef struct { u32 pad : 27; u32 b27 : 1; u32 rest : 4; } F8;
typedef struct { u32 pad : 22; u32 b22 : 1; u32 rest : 9; } F9;
typedef struct { u32 f0; u32 f4; F8 *dummy; } X;
typedef struct { u8 pad[8]; F8 f8; } B;
typedef struct { u8 pad[8]; F9 f8; } C;
typedef struct { u8 pad[0x9e]; s16 f9e; s16 fa0; s16 fa2; s16 fa4; s16 fa6; s16 fa8; } W;
typedef struct {
    u8 pad0[0x84];
    u8 f84 : 1;
    u8 pad85[3];
    W *f88;
    u8 pad8c[0x148];
    s32 *f1d4;
    u8 pad1d8[4];
    void *f1dc;
    void *f1e0;
    void *f1e4;
    void *f1e8;
    void *f1ec;
    B *f1f0;
    u8 pad1f4[8];
    C *f1fc;
    void *f200;
    u8 pad204[8];
    void *f20c;
} O;
typedef struct {
    u32 f0;
    u32 f4;
    u16 h8[0x500];
    u8 ba08;
    u8 ba09;
    u8 pada[2];
    u16 *fa0c;
    s32 fa10;
} Q;
typedef struct { u8 pad[0x24]; u8 lo : 5; u8 f5 : 1; u8 rest : 2; } E;
extern struct { u32 f0; u32 f4_unused; Q *f8; } data_02132410;
extern void UiElement_SetVisibleWithChildren(void *o, s32 f);
extern void UiNumber_SetValue(void *o, s32 a, s32 b);
extern void UiText_SetMessage(void *o, u32 a, s32 b);
extern u32 func_020f1534(u32 id);
extern u32 func_020f151c(u32 id);
extern s32 ItemMenu_GetBuyPrice(u32 id);
extern s32 ItemMenu_GetSellPrice(u32 id);
extern s32 ItemMenu_CheckPurchase(u32 id, s32 a, u32 b);
extern s32 ItemMenu_CheckSale(u32 id, u32 a, u32 b);
extern void func_020b0dd4(void *o, s32 a, s32 b, s32 c);
extern u32 UiList_GetVisibleRowCount(W *w);
extern void *ItemIcon_CopyTextureAndGetPaletteIndex(s32 a, u32 id);
extern void UiImage_SetPaletteIndex(void *o, void *p);
extern E *ItemData_GetRecord(u32 id);
extern s32 func_0210a4d8(u32 id);

typedef struct { u8 b[256]; } Row;
static inline s32 inr(u32 id) { if (id != 0 && id < 0x19c) return 1; return 0; }
s32 ItemMenu_DrawItemRow(O *o, s32 x, s32 y, u32 idx)
{
    s32 r6;
    s32 base;
    u32 r7;
    u32 r8;
    s32 cur;
    s32 r9;
    u32 id;
    W *w;

    w = o->f88;
    if (w == 0) {
        base = 0;
    } else {
        base = w->fa8 + w->fa2 + w->f9e * w->fa6;
    }
    id = data_02132410.f8->h8[idx];
    r9 = idx - base;
    if (w == 0) {
        cur = 0;
    } else {
        cur = w->fa8 + w->fa2 + w->f9e * (w->fa6 + w->fa4);
    }
    if (idx == cur) {
        UiElement_SetVisibleWithChildren(o->f1dc, 1);
    } else {
        UiElement_SetVisibleWithChildren(o->f1dc, 0);
    }
    UiText_SetMessage(o->f1f0, (u16)(data_02132410.f8->h8[idx] + 0x2af8), 0);
    r7 = func_020f1534(id) & 0xff;
    r8 = func_020f151c(id) & 0xff;
    if (data_02132410.f8->f4 == 0) {
        r6 = ItemMenu_GetBuyPrice(id);
        if (ItemMenu_CheckPurchase(id, r6, r8) != 0) {
            o->f1f0->f8.b27 = 1;
        } else {
            o->f1f0->f8.b27 = 0;
        }
    } else if (data_02132410.f8->f4 == 1) {
        r6 = ItemMenu_GetSellPrice(id);
        if (ItemMenu_CheckSale(id, r7, r8) != 0) {
            o->f1f0->f8.b27 = 1;
        } else {
            o->f1f0->f8.b27 = 0;
        }
    } else if (data_02132410.f8->f4 == 2) {
        r6 = ItemMenu_GetBuyPrice(id);
        if (ItemMenu_CheckPurchase(id, r6, r8) == 2 || (((Row *)((u8 *)data_02132410.f8 + 0x208))[data_02132410.f8->fa10].b[idx] & 1)) {
            o->f1f0->f8.b27 = 1;
        } else {
            o->f1f0->f8.b27 = 0;
        }
    }
    UiElement_SetVisibleWithChildren(o->f200, 0);
    UiElement_SetVisibleWithChildren(o->f1ec, 1);
    UiElement_SetVisibleWithChildren(o->f1e8, 1);
    UiElement_SetVisibleWithChildren(o->f1e4, 1);
    UiNumber_SetValue(o->f1ec, 0, r6);
    UiNumber_SetValue(o->f1e8, 0, r7);
    UiNumber_SetValue(o->f1e4, 0, r8);
    if (o->f84 == 1) {
        func_020b0dd4(o->f20c, 0, o->f1d4[r9], 0x80);
        if (r9 == (s32)UiList_GetVisibleRowCount(o->f88) - 1 || r9 == data_02132410.f8->ba08 - 1) {
            o->f84 = 0;
        }
    }
    UiImage_SetPaletteIndex(o->f20c, ItemIcon_CopyTextureAndGetPaletteIndex(o->f1d4[r9], id));
    if (inr(id) != 0) {
        if (ItemData_GetRecord(id)->f5 == 1) {
            UiElement_SetVisibleWithChildren(o->f1e0, 1);
        } else {
            UiElement_SetVisibleWithChildren(o->f1e0, 0);
        }
    } else {
        UiElement_SetVisibleWithChildren(o->f1e0, 0);
    }
    if (data_02132410.f8->f4 != 1 && func_0210a4d8(id) != 0) {
        o->f1fc->f8.b22 = 1;
    } else {
        o->f1fc->f8.b22 = 0;
    }
    return 1;
}
