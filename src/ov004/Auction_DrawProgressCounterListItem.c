#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct {
    u8 pad[8];
    u32 lo : 22;
    u32 f22 : 1;
    u32 mid : 6;
    u32 f29 : 1;
    u32 hi : 2;
    u8 pad2[4];
    s16 f10;
} Item;

typedef struct {
    s16 pad[6];
    s16 fc;
} Sub;

typedef struct {
    Sub *sub;
    u8 pad[4];
    u32 f8;
    u8 pad2[4];
    s16 f10;
} Item11;

typedef struct {
    u8 pad[0x95c];
    u8 *f95c;
} Ctx;

typedef struct {
    u8 pad[0xd6e];
    s8 arr[16];
} Ctx2;

typedef struct {
    u8 pad[8];
    Ctx2 *ctx;
} Glob;

extern Glob gAuction;
extern void *UiElement_FindById(void *, s32);
extern void UiText_SetMessage(void *, u16, s32);
extern u16 *Auction_GetSavedState(void);
extern void UiNumber_SetValue(void *, s32, s32);
extern s32 _s32_div_f(s32, s32);
extern void UiImage_SetTextureRectIndex(void *, u8);

s32 Auction_DrawProgressCounterListItem(void *unused, void *a, s32 unused2, s32 idx)
{
    u32 v;
    u16 *tbl;
    s32 w;
    s32 fl;
    Item *it;
    Item11 *i11;
    u8 *limits = *(u8 **)((u8 *)gAuction.ctx + 0x95c);
    Item *it13;

    it = UiElement_FindById(a, 0);
    UiText_SetMessage(it, (u16)((u32)idx + 0x1bd8), 0);
    it->f22 = *(u32 *)((u8 *)gAuction.ctx + 0x8ef0) & 1;
    v = 0;
    tbl = Auction_GetSavedState();
    switch (idx) {
    case 0: v = tbl[0]; break;
    case 1: v = tbl[1]; break;
    case 2: v = tbl[2]; break;
    case 3: v = tbl[3]; break;
    case 4: v = tbl[4]; break;
    case 5: v = tbl[5]; break;
    case 6: v = tbl[6]; break;
    case 7: v = tbl[7]; break;
    case 8: v = tbl[8]; break;
    case 9: v = tbl[9]; break;
    }
    UiNumber_SetValue(UiElement_FindById(a, 1), 0, v);
    i11 = UiElement_FindById(a, 0xb);
    w = i11->sub->fc;
    if ((s32)v >= limits[idx * 4]) {
        fl = 1;
    } else {
        w = _s32_div_f(w * v, limits[idx * 4]);
        fl = 0;
    }
    i11->f10 = w;
    i11->f8 |= 0x20000000;
    it13 = UiElement_FindById(a, 0xd);
    it13->f22 = fl;
    i11 = UiElement_FindById(a, 0x10);
    {
        s8 *ar = gAuction.ctx->arr;
        s8 c = ar[idx];
        s32 on;
        if (c == 0 || c > 6) {
            on = 0;
        } else {
            on = 1;
        }
        ((Item *)i11)->f22 = on;
        if (on) {
            UiImage_SetTextureRectIndex(i11, *(s8 *)((u8 *)gAuction.ctx + idx + 0xd6e) + 0x32);
        }
    }
    return 1;
}
