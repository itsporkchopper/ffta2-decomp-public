#include "auction_state.h"

extern AuctionControl gAuction;
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);

void Auction_InitializeMessageIds(s32 assignmentGroupIndex)
{
    u16 baseMessageId;
    gAuction.runtime->messageIds[1] = 0xabea;
    if (Auction_GetAssignmentGroupFlagMaskOne(assignmentGroupIndex) == 0) {
        baseMessageId = 0xabe9;
        gAuction.runtime->messageIds[0] = baseMessageId;
        gAuction.runtime->messageIds[2] = baseMessageId + 2;
        gAuction.runtime->messageIds[3] = baseMessageId + 3;
        gAuction.runtime->messageIds[4] = baseMessageId + 4;
        gAuction.runtime->messageIds[5] = baseMessageId + 5;
        gAuction.runtime->messageIds[6] = baseMessageId + 6;
    } else {
        baseMessageId = 0xabf0;
        gAuction.runtime->messageIds[0] = baseMessageId;
        gAuction.runtime->messageIds[2] = baseMessageId + 1;
        gAuction.runtime->messageIds[3] = baseMessageId + 2;
        gAuction.runtime->messageIds[4] = baseMessageId + 3;
        gAuction.runtime->messageIds[5] = baseMessageId + 4;
        gAuction.runtime->messageIds[6] = baseMessageId + 5;
    }
}
