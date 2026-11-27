#include "types.h"

typedef struct E { s8 c[5]; } E;
typedef struct S { u8 pad[0x3e8]; s32 idx; } S;
extern S *gAuctionSub;
extern u8 *Auction_GetSavedState(void);
extern s32 Auction_GetAssignedBidder(s32);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskTwo(s32);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);

s32 AuctionSub_SelectInfoMessageId(void)
{
    s32 r = 0xabf9;
    s32 i;
    u8 *base;
    base = Auction_GetSavedState();
    i = 0;
    goto c;
b:
    {
        s8 *q = (s8 *)(base + gAuctionSub->idx * 5);
        s32 c;
        q += i;
        c = q[0x74];
        if (c == 0) goto e;
        if (Auction_GetAssignedBidder(c) == 0x20) {
            r = 0xabfa;
            if (Auction_GetAssignmentGroupFlagMaskTwo(Auction_GetAssignmentGroupIndex(c)) != 0) r = 0xabfb;
        }
        i++;
    }
c:
    if (i < 4) goto b;
e:
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne() != 0) r = 0xabfb;
    return r;
}
