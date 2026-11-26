#include "types.h"

extern u32 data_021318a8;
extern void AuctionSub_CountSavedVariableValues(s32);
extern u32 func_020d3a5c(void);
extern void AuctionSub_AddPresetBidders(s32);
extern void AuctionSub_AddConfiguredBidders(s32);
extern void AuctionSub_AddEligibleBiddersByChance(s32);

void AuctionSub_BuildBidderList(s32 a)
{
    AuctionSub_CountSavedVariableValues(a);
    data_021318a8 = 0;
    if (func_020d3a5c() == 0x172 && (a == 2 || a == 5)) {
        AuctionSub_AddPresetBidders(a);
        return;
    }
    AuctionSub_AddConfiguredBidders(a);
    AuctionSub_AddEligibleBiddersByChance(a);
}
