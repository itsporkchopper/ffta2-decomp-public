#include "auction_data.h"
#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;
extern s32 Auction_GetBidderListCount(void);
extern u32 EventScript_GetSavedEventState(void);
extern s32 SaveData_GetFlag(u16);
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern u32 Rand_NextU32(s32);
extern void AuctionSub_TryAddBidder(s32);

void AuctionSub_AddEligibleBiddersByChance(s32 auctionAreaId)
{
    s32 i;
    s32 t;
    s32 v;
    AuctionBidderData *bidderData;
    u32 savedEventState;
    if (Auction_GetBidderListCount() >= 6) return;
    savedEventState = EventScript_GetSavedEventState();
    t = 0;
    goto c1;
b1:
    i = 0;
    goto c2;
b2:
    {
        bidderData = Auction_GetBidderData(i);
        v = 1;
        if (bidderData->minEventState != 0) {
            if (bidderData->minEventState > savedEventState) v = 0;
        }
        if (bidderData->requiredFlagOffset != 0) {
            if (SaveData_GetFlag(bidderData->requiredFlagOffset + 0x2e0) == 0) v = 0;
        }
        if (bidderData->requiredAreaId != 0) {
            if (WorldMap_IsAreaEntryEnabled(bidderData->requiredAreaId) == 0) v = 0;
        }
        if (bidderData->minEventState == 0 && bidderData->requiredFlagOffset == 0 && bidderData->requiredAreaId == 0) v = 0;
        if (v == 0) goto next;
        v = 0;
        if (auctionAreaId == 2) v = bidderData->chanceByKind[0];
        if (auctionAreaId == 5) v = bidderData->chanceByKind[1];
        if (auctionAreaId == 9) v = bidderData->chanceByKind[2];
        if (auctionAreaId == 10) v = bidderData->chanceByKind[3];
        if (auctionAreaId == 0x11) v = bidderData->chanceByKind[4];
        if (t == 5) v = 100;
        if (v == 0) goto next;
        if (Rand_NextU32(0) % 100 > v) goto next;
        AuctionSub_TryAddBidder(i);
        if (Auction_GetBidderListCount() == 6) return;
        if (gAuctionSub->bidderCountLimit == Auction_GetBidderListCount()) return;
        if (Auction_GetBidderListCount() >= gAuctionSub->bidderCountTarget) return;
    }
next:
    i++;
c2:
    if (i < 0x20) goto b2;
    t++;
c1:
    if (t < 6) goto b1;
}
