#include "types.h"

typedef struct X { u8 a, b, c, d, p[4]; } X;
typedef struct B { u8 pad[0x9f]; u8 x : 5; u8 f5 : 1; u8 f6 : 1; u8 f7 : 1; u8 f8 : 1; } B;
typedef struct G { u8 pad[0x3e8]; s32 idx; } G;
typedef struct E { u8 p[4]; u16 w4; } E;
extern X gAuctionFirstBidderSlotValue0[];
extern X gAuctionFirstBidderSlotValue1[];
extern X gAuctionFirstBidderSlotValue2[];
extern X gAuctionFirstBidderSlotValue3[];
extern u32 gAuctionChargeAmountArgument;
extern G *gAuctionSub;
extern s32 SaveData_GetByteVariable(s32);
extern void AuctionSub_ComputeTypeByteTotals(s32, u8 *, u8 *, u8 *, u8 *);
extern B *Auction_GetSavedState(void);
extern E *Auction_GetAssignmentGroupData(s32);

#pragma opt_loop_invariants off
#pragma opt_lifetimes off
void AuctionSub_InitializeTypeValueRows(void)
{
    u8 a, b, c, d;
    B *p;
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
    AuctionSub_ComputeTypeByteTotals(i, &a, &b, &c, &d);
    i = 0;
    goto c2;
b2:
    gAuctionFirstBidderSlotValue0[i].a = a;
    gAuctionFirstBidderSlotValue1[i].a = b;
    gAuctionFirstBidderSlotValue2[i].a = c;
    gAuctionFirstBidderSlotValue3[i].a = d;
    i++;
c2:
    if (i < 6) goto b2;
    p = Auction_GetSavedState();
    if (p->f5) gAuctionFirstBidderSlotValue0[0].a++;
    if (p->f6) gAuctionFirstBidderSlotValue0[0].b++;
    if (p->f7) gAuctionFirstBidderSlotValue0[0].c++;
    if (p->f8) gAuctionFirstBidderSlotValue0[0].d++;
    gAuctionChargeAmountArgument = Auction_GetAssignmentGroupData(gAuctionSub->idx)->w4;
}
