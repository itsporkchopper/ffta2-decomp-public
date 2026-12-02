#include "types.h"

extern u32 gAuctionBidderListCount;
extern void AuctionSub_CountSavedVariableValues(s32);
extern u32 EventScript_GetSavedEventState(void);
extern void AuctionSub_AddPresetBidders(s32);
extern void AuctionSub_AddConfiguredBidders(s32);
extern void AuctionSub_AddEligibleBiddersByChance(s32);

void AuctionSub_BuildBidderList(s32 auctionAreaId)
{
    AuctionSub_CountSavedVariableValues(auctionAreaId);
    gAuctionBidderListCount = 0;
    if (EventScript_GetSavedEventState() == 0x172 && (auctionAreaId == 2 || auctionAreaId == 5)) {
        AuctionSub_AddPresetBidders(auctionAreaId);
        return;
    }
    AuctionSub_AddConfiguredBidders(auctionAreaId);
    AuctionSub_AddEligibleBiddersByChance(auctionAreaId);
}
