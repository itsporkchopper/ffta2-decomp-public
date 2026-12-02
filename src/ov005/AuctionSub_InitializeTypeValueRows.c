#include "auction_data.h"
#include "auction_sub_state.h"

typedef struct FirstBidderSlotValueRow { u8 a, b, c, d, p[4]; } FirstBidderSlotValueRow;
#include "save_data.h"
extern FirstBidderSlotValueRow gAuctionFirstBidderSlotValue0[];
extern FirstBidderSlotValueRow gAuctionFirstBidderSlotValue1[];
extern FirstBidderSlotValueRow gAuctionFirstBidderSlotValue2[];
extern FirstBidderSlotValueRow gAuctionFirstBidderSlotValue3[];
extern u32 gAuctionChargeAmountArgument;
extern AuctionSubState *gAuctionSub;
extern s32 SaveData_GetByteVariable(s32);
extern void AuctionSub_ComputeTypeByteTotals(s32, u8 *, u8 *, u8 *, u8 *);
extern SaveAuctionState *Auction_GetSavedState(void);

#pragma opt_loop_invariants off
#pragma opt_lifetimes off
void AuctionSub_InitializeTypeValueRows(void)
{
    u8 typeByte3Total, typeByte2Total, typeByte1Total, typeByte0Total;
    SaveAuctionState *savedState;
    s32 i;
    s32 z;
    i = 0;
    z = i;
    goto c1;
b1:
    gAuctionFirstBidderSlotValue0[i].a = z;
    gAuctionFirstBidderSlotValue1[i].a = z;
    gAuctionFirstBidderSlotValue2[i].a = z;
    gAuctionFirstBidderSlotValue3[i].a = z;
    i++;
c1:
    if (i < 6) goto b1;
    i = SaveData_GetByteVariable(0x16);
    AuctionSub_ComputeTypeByteTotals(i, &typeByte3Total, &typeByte2Total, &typeByte1Total, &typeByte0Total);
    i = 0;
    goto c2;
b2:
    gAuctionFirstBidderSlotValue0[i].a = typeByte3Total;
    gAuctionFirstBidderSlotValue1[i].a = typeByte2Total;
    gAuctionFirstBidderSlotValue2[i].a = typeByte1Total;
    gAuctionFirstBidderSlotValue3[i].a = typeByte0Total;
    i++;
c2:
    if (i < 6) goto b2;
    savedState = Auction_GetSavedState();
    if (((u32)savedState->flagBytes[3] << 26) >> 31) gAuctionFirstBidderSlotValue0[0].a++;
    if (((u32)savedState->flagBytes[3] << 25) >> 31) gAuctionFirstBidderSlotValue0[0].b++;
    if (((u32)savedState->flagBytes[3] << 24) >> 31) gAuctionFirstBidderSlotValue0[0].c++;
    if ((u32)(savedState->flagBytes[4] << 31) >> 31) gAuctionFirstBidderSlotValue0[0].d++;
    gAuctionChargeAmountArgument = Auction_GetAssignmentGroupData(gAuctionSub->assignmentGroupIndex)->chargeAmount;
}
