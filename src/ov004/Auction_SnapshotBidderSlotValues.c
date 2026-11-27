#include "types.h"
extern volatile u8 gAuctionFirstBidderSlotValue0[][8];
extern volatile u8 gAuctionFirstBidderSlotValue1[][8];
extern volatile u8 gAuctionFirstBidderSlotValue2[][8];
extern volatile u8 gAuctionFirstBidderSlotValue3[][8];
extern volatile u8 data_021318b0[][8];
extern volatile u8 data_021318b1[][8];
extern volatile u8 data_021318b2[][8];
extern volatile u8 data_021318b3[][8];
extern s32 func_020e8b6c(void);
void Auction_SnapshotBidderSlotValues(void)
{
    s32 i = 0;
    goto cond;
body:
    data_021318b0[i][0] = gAuctionFirstBidderSlotValue0[i][0];
    data_021318b1[i][0] = gAuctionFirstBidderSlotValue1[i][0];
    data_021318b2[i][0] = gAuctionFirstBidderSlotValue2[i][0];
    data_021318b3[i][0] = gAuctionFirstBidderSlotValue3[i][0];
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
}
