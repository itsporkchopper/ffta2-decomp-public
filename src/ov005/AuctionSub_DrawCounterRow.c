#include "types.h"
#pragma opt_propagation off

typedef struct Q { u8 pad[8]; u32 a : 22; u32 f : 1; u32 b : 9; } Q;
typedef struct Z { u8 pad[0xc]; s16 s; } Z;
typedef struct R { Z *p; u8 pad[4]; u32 fl; u8 pad2[4]; s16 s10; } R;
typedef struct H { u16 s[10]; } H;
typedef struct G { u8 pad[0x3f4]; u32 v; } G;
extern G *gAuctionSub;
extern u8 *Auction_GetProgressCounterData(s32);
extern void *UiElement_FindById(void *, s32);
extern void UiText_SetMessage(void *, u16, s32);
extern H *Auction_GetSavedState(void);
extern void UiNumber_SetValue(void *, s32, s32);
extern void UiElement_SetVisibleWithChildren(void *, s32);

s32 AuctionSub_DrawCounterRow(void *unused, void *w, void *unused2, u32 idx)
{
    s32 n;
    u8 *t;
    Q *q;
    R *r;
    H *h;
    s32 v;
    s32 lim;
    Z *z;
    t = Auction_GetProgressCounterData(0);
    q = UiElement_FindById(w, 0);
    UiText_SetMessage(q, idx + 0x1bd8, 0);
    q->f = gAuctionSub->v;
    n = 0;
    h = Auction_GetSavedState();
    switch (idx) {
    case 0: n = h->s[0]; break;
    case 1: n = h->s[1]; break;
    case 2: n = h->s[2]; break;
    case 3: n = h->s[3]; break;
    case 4: n = h->s[4]; break;
    case 5: n = h->s[5]; break;
    case 6: n = h->s[6]; break;
    case 7: n = h->s[7]; break;
    case 8: n = h->s[8]; break;
    case 9: n = h->s[9]; break;
    }
    UiNumber_SetValue(UiElement_FindById(w, 1), 0, n);
    r = UiElement_FindById(w, 0xb);
    lim = t[idx * 4];
    z = r->p;
    v = z->s;
    if (n >= lim) {
        n = 1;
    } else {
        v = v * n / lim;
        n = 0;
    }
    r->s10 = v;
    r->fl |= 0x20000000;
    q = UiElement_FindById(w, 0xd);
    q->f = n;
    UiElement_SetVisibleWithChildren(UiElement_FindById(w, 0xf), 0);
    return 1;
}

#pragma opt_propagation reset
