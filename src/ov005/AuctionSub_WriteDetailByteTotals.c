#include "auction_data.h"
#include "auction_sub_state.h"
#include "save_data.h"
extern AuctionSubState *gAuctionSub;
extern SaveAuctionState *Auction_GetSavedState(void);
extern void AuctionSub_WriteTwoDigitTiles(void *, s32, s32, s32);

void AuctionSub_WriteDetailByteTotals(void *tilemap)
{
    u16 typeByte3Total, typeByte2Total, typeByte1Total;
    s32 i;
    SaveAuctionState *savedState;
    savedState = Auction_GetSavedState();
    typeByte3Total = 0;
    typeByte2Total = 0;
    typeByte1Total = 0;
    i = 0;
    goto c1;
b1:
    {
        s32 lineupEntry;
        AuctionGroupRecord *auctionGroup;
        s8 *lineupBase = (s8 *)savedState->groupLineupAreaIds + gAuctionSub->assignmentGroupIndex * 5;
        lineupEntry = *(lineupBase + i);
        if (lineupEntry == 0) goto out;
        auctionGroup = Auction_GetGroupRecord(lineupEntry);
        typeByte3Total = typeByte3Total + auctionGroup->typeBytes[3];
        typeByte2Total = typeByte2Total + auctionGroup->typeBytes[2];
        typeByte1Total = typeByte1Total + auctionGroup->typeBytes[1];
    }
    i++;
c1:
    if (i < 5) goto b1;
out:
    AuctionSub_WriteTwoDigitTiles(tilemap, 0x10, 3, typeByte3Total);
    AuctionSub_WriteTwoDigitTiles(tilemap, 0x16, 3, typeByte2Total);
    AuctionSub_WriteTwoDigitTiles(tilemap, 0x1c, 3, typeByte1Total);
}
