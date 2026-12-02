#include "auction_data.h"
#include "auction_sub_state.h"
#pragma opt_propagation off

typedef struct Q { u8 pad[8]; u32 a : 22; u32 f : 1; u32 b : 9; } Q;
typedef struct Z { u8 pad[0xc]; s16 s; } Z;
typedef struct R { Z *p; u8 pad[4]; u32 fl; u8 pad2[4]; s16 s10; } R;
#include "save_data.h"
extern AuctionSubState *gAuctionSub;
extern void *UiElement_FindById(void *, s32);
extern void UiText_SetMessage(void *, u16, s32);
extern SaveAuctionState *Auction_GetSavedState(void);
extern void UiNumber_SetValue(void *, s32, s32);
extern void UiElement_SetVisibleWithChildren(void *, s32);

s32 AuctionSub_DrawCounterRow(void *unused, void *elementStorage, void *unused2, u32 counterIndex)
{
    s32 n;
    AuctionByteRow *counterData;
    Q *q;
    R *r;
    SaveAuctionState *savedState;
    s32 v;
    s32 counterLimit;
    Z *z;
    counterData = Auction_GetProgressCounterData(0);
    q = UiElement_FindById(elementStorage, 0);
    UiText_SetMessage(q, counterIndex + 0x1bd8, 0);
    q->f = gAuctionSub->counterLabelVisible;
    n = 0;
    savedState = Auction_GetSavedState();
    switch (counterIndex) {
    case 0: n = savedState->progressCounters[0]; break;
    case 1: n = savedState->progressCounters[1]; break;
    case 2: n = savedState->progressCounters[2]; break;
    case 3: n = savedState->progressCounters[3]; break;
    case 4: n = savedState->progressCounters[4]; break;
    case 5: n = savedState->progressCounters[5]; break;
    case 6: n = savedState->progressCounters[6]; break;
    case 7: n = savedState->progressCounters[7]; break;
    case 8: n = savedState->progressCounters[8]; break;
    case 9: n = savedState->progressCounters[9]; break;
    }
    UiNumber_SetValue(UiElement_FindById(elementStorage, 1), 0, n);
    r = UiElement_FindById(elementStorage, 0xb);
    counterLimit = counterData[counterIndex].values[0];
    z = r->p;
    v = z->s;
    if (n >= counterLimit) {
        n = 1;
    } else {
        v = v * n / counterLimit;
        n = 0;
    }
    r->s10 = v;
    r->fl |= 0x20000000;
    q = UiElement_FindById(elementStorage, 0xd);
    q->f = n;
    UiElement_SetVisibleWithChildren(UiElement_FindById(elementStorage, 0xf), 0);
    return 1;
}

#pragma opt_propagation reset
