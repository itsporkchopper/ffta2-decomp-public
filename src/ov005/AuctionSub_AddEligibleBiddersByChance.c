#include "types.h"

typedef struct { u16 h0; u16 h2; u8 b4; u8 b5; u8 b6; u8 b7; u8 b8; u8 b9; } E;
typedef struct { u8 pad[8]; s32 cap; s32 lim; } G;

extern G *gAuctionSub;
extern s32 Auction_GetBidderListCount(void);
extern u32 EventScript_GetSavedEventState(void);
extern E *Auction_GetBidderData(s32);
extern s32 SaveData_GetFlag(u16);
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern u32 Rand_NextU32(s32);
extern void AuctionSub_TryAddBidder(s32);

void AuctionSub_AddEligibleBiddersByChance(s32 k)
{
    s32 i;
    s32 t;
    s32 v;
    E *p;
    u32 lim;
    if (Auction_GetBidderListCount() >= 6) return;
    lim = EventScript_GetSavedEventState();
    t = 0;
    goto c1;
b1:
    i = 0;
    goto c2;
b2:
    {
        p = Auction_GetBidderData(i);
        v = 1;
        if (p->h0 != 0) {
            if (p->h0 > lim) v = 0;
        }
        if (p->h2 != 0) {
            if (SaveData_GetFlag(p->h2 + 0x2e0) == 0) v = 0;
        }
        if (p->b4 != 0) {
            if (WorldMap_IsAreaEntryEnabled(p->b4) == 0) v = 0;
        }
        if (p->h0 == 0 && p->h2 == 0 && p->b4 == 0) v = 0;
        if (v == 0) goto next;
        v = 0;
        if (k == 2) v = p->b5;
        if (k == 5) v = p->b6;
        if (k == 9) v = p->b7;
        if (k == 10) v = p->b8;
        if (k == 0x11) v = p->b9;
        if (t == 5) v = 100;
        if (v == 0) goto next;
        if (Rand_NextU32(0) % 100 > v) goto next;
        AuctionSub_TryAddBidder(i);
        if (Auction_GetBidderListCount() == 6) return;
        if (gAuctionSub->lim == Auction_GetBidderListCount()) return;
        if (Auction_GetBidderListCount() >= gAuctionSub->cap) return;
    }
next:
    i++;
c2:
    if (i < 0x20) goto b2;
    t++;
c1:
    if (t < 6) goto b1;
}
