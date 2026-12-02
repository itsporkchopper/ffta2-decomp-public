#include "auction_sub_window_presets.h"
#include "auction_sub_state.h"
#pragma opt_lifetimes off

#include "save_data.h"

extern AuctionSubState *gAuctionSub;

extern SaveAuctionState *Auction_GetSavedState(void);
extern s32 Auction_GetAssignedBidder(s32);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern u8 SaveData_GetByteVariable(u32 variableIndex);
extern u32 Auction_TestMappedAssignmentGroupFlag(u32 groupOrAssignmentSelector);

s32 AuctionSub_UpdateChoiceHelpState(void)
{
    SaveAuctionState *savedState;
    s32 r;
    s32 i;

    gAuctionSubChoiceHelpMessageIds[0] = 0xabfc;
    gAuctionSubChoiceHelpMessageIds[3] = 0xabfc + 0xe;
    i = 0;
    r = 1;
    savedState = Auction_GetSavedState();
    for (;;) {
        s8 lineupEntry = *((s8 *)savedState->groupLineupAreaIds + gAuctionSub->assignmentGroupIndex * 5 + i);
        i++;
        if (lineupEntry == 0) {
            break;
        }
        if (Auction_GetAssignedBidder(lineupEntry) == 0x20) {
            r = 0;
            break;
        }
    }
    if (r != 0) {
        gAuctionSubChoiceHelpMessageIds[3] = 0xac0b;
    }
    if (r != 0) {
        if (r == 0) {
            gAuctionSubChoiceHelpMessageIds[3] = 0xac0d;
        }
    }
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne() != 0) {
        gAuctionSubChoiceHelpMessageIds[3] = 0xabff;
    }
    if ((u32)(savedState->flagBytes[0] << 31) >> 31 == 0) {
        gAuctionSubChoiceHelpMessageIds[0] = 0xabfe;
        return 1;
    }
    r = 0;
    if (Auction_TestMappedAssignmentGroupFlag(SaveData_GetByteVariable(0x16)) != 0) {
        gAuctionSubChoiceHelpMessageIds[0] = 0xabfd;
        gAuctionSubChoiceHelpMessageIds[3] = 0xabfd + 0x15;
        r = 1;
    }
    return r;
}

u16 gAuctionSubChoiceHelpMessageIds[4] = { 44028, 44038, 44040, 44042 };
