#include "types.h"
#pragma opt_lifetimes off

typedef struct { u16 h0; u16 pad[2]; u16 h6; } D;
typedef struct { u8 pad[0x9c]; u8 f9c : 1; } Q;

extern D gAuctionSubChoiceHelpMessageIds;
extern u8 *gAuctionSub;

extern Q *Auction_GetSavedState(void);
extern s32 Auction_GetAssignedBidder(s32);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern void SaveData_GetByteVariable(u32);
extern s32 Auction_TestMappedAssignmentGroupFlag(void);

s32 AuctionSub_UpdateChoiceHelpState(void)
{
    Q *q;
    s32 r;
    s32 i;

    gAuctionSubChoiceHelpMessageIds.h0 = 0xabfc;
    gAuctionSubChoiceHelpMessageIds.h6 = 0xabfc + 0xe;
    i = 0;
    r = 1;
    q = Auction_GetSavedState();
    for (;;) {
        u8 *pp = (u8 *)q + *(s32 *)(gAuctionSub + 0x3e8) * 5;
        s8 c = *(s8 *)((u8 *)pp + 0x74 + i);
        i++;
        if (c == 0) {
            break;
        }
        if (Auction_GetAssignedBidder(c) == 0x20) {
            r = 0;
            break;
        }
    }
    if (r != 0) {
        gAuctionSubChoiceHelpMessageIds.h6 = 0xac0b;
    }
    if (r != 0) {
        if (r == 0) {
            gAuctionSubChoiceHelpMessageIds.h6 = 0xac0d;
        }
    }
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne() != 0) {
        gAuctionSubChoiceHelpMessageIds.h6 = 0xabff;
    }
    if (q->f9c == 0) {
        gAuctionSubChoiceHelpMessageIds.h0 = 0xabfe;
        return 1;
    }
    r = 0;
    SaveData_GetByteVariable(0x16);
    if (Auction_TestMappedAssignmentGroupFlag() != 0) {
        gAuctionSubChoiceHelpMessageIds.h0 = 0xabfd;
        gAuctionSubChoiceHelpMessageIds.h6 = 0xabfd + 0x15;
        r = 1;
    }
    return r;
}
