#include "types.h"

typedef struct { u8 pad[0x7c]; u8 *sub; } Obj;
typedef struct { u8 b[4]; } T4;
typedef struct { u8 pad0; u8 b1; u16 h2; } Ent4;

extern u8 *gAuctionSub;
extern const u8 gAuctionFirstBidderSlotValue0[4];

extern u32 *UiElement_FindById(void *, u32);
extern void UiText_SetMessage(void *, u32, u32);
extern void UiElement_SetVisibleWithChildren(void *, u32);
extern void UiImage_SetTextureRectIndex(void *, u32);
extern u8 *Auction_GetActionChoiceData(u32);
extern void UiNumber_SetValue(void *, u32, u32);
extern void UiElement_SetDimmedWithChildren(void *, u32);
extern void UiElements_SetListRowTextYOffset(void *, u32);

static inline s32 get_idx(Obj *o)
{
    u8 *s = o->sub;
    if (s == 0) {
        return 0;
    }
    return *(s16 *)(s + 0x9e) * (*(s16 *)(s + 0xa6) + *(s16 *)(s + 0xa4))
           + (*(s16 *)(s + 0xa8) + *(s16 *)(s + 0xa2));
}

u32 AuctionSub_DrawActionChoiceRow(Obj *o, void *h, u32 unused, s32 idx)
{
    u32 *w;
    BOOL eq;
    Ent4 *p;
    u8 t[4];

    UiText_SetMessage(UiElement_FindById(h, 4), (u16)(idx + 0x3e9b), 0);
    {
        s32 v;
        u8 *sb = o->sub;
        if (sb != 0) { v = *(s16 *)(sb + 0x9e) * (*(s16 *)(sb + 0xa6) + *(s16 *)(sb + 0xa4)) + (*(s16 *)(sb + 0xa8) + *(s16 *)(sb + 0xa2)); } else { v = 0; }
        if (v != idx) eq = 0; else eq = 1;
    }
    UiElement_SetVisibleWithChildren(UiElement_FindById(h, 0), (u8)eq);
    w = UiElement_FindById(h, 5);
    if (idx >= 4) {
        w[2] &= ~0x400000;
    } else {
        UiImage_SetTextureRectIndex(w, (u8)(idx + 8));
        w[2] |= 0x400000;
    }
    if (idx >= 0 && idx <= 3) {
        p = (Ent4 *)(Auction_GetActionChoiceData(0) + 4) + idx;
        UiNumber_SetValue(UiElement_FindById(h, 6), 0, p->h2);
        t[0] = gAuctionFirstBidderSlotValue0[0];
        t[1] = gAuctionFirstBidderSlotValue0[1];
        t[2] = gAuctionFirstBidderSlotValue0[2];
        t[3] = gAuctionFirstBidderSlotValue0[3];
        idx = t[idx];
        if (p->h2 > *(s32 *)(gAuctionSub + 0x158) || idx == p->b1) {
            UiElement_FindById(h, 4)[2] |= 0x8000000;
            UiElement_SetDimmedWithChildren(UiElement_FindById(h, 6), 1);
            UiElement_SetDimmedWithChildren(UiElement_FindById(h, 0xb), 1);
        } else {
            UiElement_FindById(h, 4)[2] &= ~0x8000000;
            UiElement_SetDimmedWithChildren(UiElement_FindById(h, 6), 0);
            UiElement_SetDimmedWithChildren(UiElement_FindById(h, 0xb), 0);
        }
        UiNumber_SetValue(UiElement_FindById(h, 0xb), 0, idx);
    } else {
        void *q;
        UiElements_SetListRowTextYOffset(h, 0x10);
        UiElement_FindById(h, 4)[2] &= ~0x8000000;
        q = UiElement_FindById(h, 6);
        UiElement_SetVisibleWithChildren(q, 0);
        UiElement_SetDimmedWithChildren(q, 0);
        q = UiElement_FindById(h, 0xb);
        UiElement_SetVisibleWithChildren(q, 0);
        UiElement_SetDimmedWithChildren(q, 0);
    }
    return 1;
}
