#include "auction_sub_state.h"

#include "save_data.h"
extern AuctionSubState *gAuctionSub;
extern SaveAuctionState *Auction_GetSavedState(void);
extern s32 Auction_GetAssignedBidder(s32);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskTwo(s32);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);

s32 AuctionSub_SelectInfoMessageId(void)
{
    s32 messageId = 0xabf9;
    s32 i;
    SaveAuctionState *savedState;
    savedState = Auction_GetSavedState();
    i = 0;
    goto c;
b:
    {
        s8 *groupLineupBytes = (s8 *)savedState + gAuctionSub->assignmentGroupIndex * sizeof(savedState->groupLineupAreaIds[0]);
        s32 lineupEntry;
        groupLineupBytes += i;
        lineupEntry = ((SaveAuctionState *)groupLineupBytes)->groupLineupAreaIds[0][0]; /* groupLineupAreaIds[assignmentGroupIndex][i] */
        if (lineupEntry == 0) goto e;
        if (Auction_GetAssignedBidder(lineupEntry) == 0x20) {
            messageId = 0xabfa;
            if (Auction_GetAssignmentGroupFlagMaskTwo(Auction_GetAssignmentGroupIndex(lineupEntry)) != 0) messageId = 0xabfb;
        }
        i++;
    }
c:
    if (i < 4) goto b;
e:
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne() != 0) messageId = 0xabfb;
    return messageId;
}
