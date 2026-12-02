#include "system_data.h"
#include "auction_data.h"

#pragma opt_strength_reduction off
extern void CallbackQueue_WaitForVBlanks(s32 requestedVBlankCount);
extern void Auction_SetAssignedBidder(s32 areaId, u32 bidderId);

void Auction_InitializeAssignedBiddersFromTable(void)
{
    AuctionGroupRecord *groupRecords;
    s32 i;
    s32 one;
    SystemData_LoadTable(0x1b, 0x1b - 0x1c);
    one = 1;
    for (;;) {
        if (SystemData_PollLoads() != 0) break;
        CallbackQueue_WaitForVBlanks(one);
    }
    groupRecords = Auction_GetGroupRecord(0);
    i = 0;
    goto cond;
body:
    Auction_SetAssignedBidder(i, groupRecords[i].assignedBidderId);
    i++;
cond:
    if (i < 0x15) goto body;
    SystemData_FreeTable(0x1b);
}
