#include "auction_state.h"
#include "save_data.h"
extern AuctionControl gAuction;
extern u8 SaveData_GetByteVariable(int);
extern void Auction_GetAssignmentGroupIndex(u32 groupOrAssignmentSelector);
extern SaveAuctionState *Auction_GetSavedState(void);
extern int Auction_GetBidderListCount(void);
extern void SaveData_SetFlag(int, int);
extern int SaveData_GetFlag(int);

#define BIDDER_ID_AT(i) (*(s8 *)(((u8 *)gAuction.runtime) + (i) * 0x118 + 0x127))

#pragma opt_strength_reduction off
void Auction_SetPresentBidderFlags(void)
{
    int i;
    Auction_GetAssignmentGroupIndex(SaveData_GetByteVariable(0x16));
    Auction_GetSavedState();
    i = 1;
    goto cond;
body:
    if (BIDDER_ID_AT(i) == 0xf) SaveData_SetFlag(0x6e0, 1);
    if (BIDDER_ID_AT(i) == 0x16) {
        SaveData_SetFlag(0x6e1, 1);
        SaveData_SetFlag(0x6e1 + 0xba, 1);
    }
    if (BIDDER_ID_AT(i) == 0xb) SaveData_SetFlag(0x6e1 - 0x14, 1);
    if (BIDDER_ID_AT(i) == 0x1f) SaveData_SetFlag(0x6e1 - 0x13, 1);
    if (!SaveData_GetFlag(0x4ca) && BIDDER_ID_AT(i) == 0x1d) SaveData_SetFlag(0x6e1 - 0x15, 1);
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
}
