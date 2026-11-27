#include "types.h"

typedef struct {
    u8 pad[0x9e];
    s16 f9e;
    s16 fa0;
    s16 fa2;
    s16 fa4;
    s16 fa6;
    s16 fa8;
} Inner;

typedef struct {
    u8 pad[0x9f];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 c0 : 1;
} Flags;

typedef struct {
    u8 pad[0x7c];
    Inner *inner;
} Obj;

extern void *UiElement_FindById(void *, s32);
extern void UiElement_SetVisibleWithChildren(void *, u8);
extern Flags *Auction_GetSavedState(void);
extern void UiText_SetMessage(void *, u32, s32);

s32 Auction_DrawProgressDetailListItem(Obj *o, void *a, s32 unused, s32 c)
{
    s32 v = 0x3e99;
    s32 sel;
    s32 cur;
    Inner *p = o->inner;
    Flags *r;
    void *h;

    cur = (p == 0) ? 0 : p->f9e * (p->fa6 + p->fa4) + (p->fa8 + p->fa2);
    if (cur == c) {
        sel = 1;
    } else {
        sel = 0;
    }
    h = UiElement_FindById(a, 0);
    UiElement_SetVisibleWithChildren(h, sel);
    r = Auction_GetSavedState();
    switch (c) {
    case 0: if (r->b4) v = 0x1be3; break;
    case 1: if (r->b3) v = 0x1be2; break;
    case 2: if (r->b5) v = 0x1be4; break;
    case 3: if (r->b6) v = 0x1be5; break;
    case 4: if (r->b7) v = 0x1be6; break;
    case 5: if (r->c0) v = 0x1be7; break;
    }
    UiText_SetMessage(UiElement_FindById(a, 5), (u16)v, 0);
    return 1;
}
