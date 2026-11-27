#include "types.h"

extern u32 gAuctionBidderListCount;
extern void AuctionSub_CountSavedVariableValues(s32);
extern u32 EventScript_GetSavedEventState(void);
extern void AuctionSub_AddPresetBidders(s32);
extern void AuctionSub_AddConfiguredBidders(s32);
extern void AuctionSub_AddEligibleBiddersByChance(s32);

void AuctionSub_BuildBidderList(s32 a)
{
    AuctionSub_CountSavedVariableValues(a);
    gAuctionBidderListCount = 0;
    if (EventScript_GetSavedEventState() == 0x172 && (a == 2 || a == 5)) {
        AuctionSub_AddPresetBidders(a);
        return;
    }
    AuctionSub_AddConfiguredBidders(a);
    AuctionSub_AddEligibleBiddersByChance(a);
}
