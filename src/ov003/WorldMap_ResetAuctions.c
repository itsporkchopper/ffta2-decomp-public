#include "auction_data.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "save_data.h"

extern u8 gAuctionOutcomeSequencePending;
extern u8 gAuctionSubInitialBranchEntered;
extern SaveAuctionState *Auction_GetSavedState(void);
extern u8 Auction_GetAssignedBidder(s32);
extern u32 EventScript_GetSavedEventState(void);
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern void WorldMap_RollAuctionRewards(AuctionAssignmentGroupData *, s32);

void WorldMap_ResetAuctions(void)
{
    s32 groupActive;
    s32 linkedAreaCount;
    AuctionAssignmentGroupData *assignmentGroup;
    u32 savedEventState;
    SaveAuctionState *auctionState;
    s32 i;
    s32 j;

    auctionState = Auction_GetSavedState();
    auctionState->flagBytes[0] &= ~2;
    auctionState->flagBytes[0] &= ~4;
    auctionState->flagBytes[0] &= ~8;
    auctionState->flagBytes[0] &= ~0x10;
    auctionState->flagBytes[0] &= ~0x20;
    gAuctionSubInitialBranchEntered = 0;
    gAuctionOutcomeSequencePending = 0;
    i = 0;
    goto c1;
b1:
    auctionState->areaResultBidderIds[i] = Auction_GetAssignedBidder(i);
    i++;
c1:
    if (i < 0x15) goto b1;
    j = 0;
    goto c2;
b2:
    i = 0;
    goto c3;
b3:
    auctionState->groupLineupAreaIds[j][i] = 0;
    i++;
c3:
    if (i < 5) goto b3;
    j++;
c2:
    if (j < 8) goto b2;
    savedEventState = EventScript_GetSavedEventState();
    i = 0;
    goto c4;
b4:
    groupActive = 0;
    assignmentGroup = Auction_GetAssignmentGroupData(i);
    if (assignmentGroup->areaId != 0) {
        if (assignmentGroup->minEventState != 0) {
            if (savedEventState >= assignmentGroup->minEventState) groupActive = 1;
        }
        if (assignmentGroup->requiredAreaId != 0) {
            if (WorldMap_IsAreaEntryEnabled(assignmentGroup->requiredAreaId) != 0) groupActive = 1;
        }
    }
    if (groupActive != 0) {
        WorldMap_RollAuctionRewards(assignmentGroup, i);
        linkedAreaCount = 0;
        if (assignmentGroup->linkedAreaIds[0] != 0) {
            if (WorldMap_IsAreaEntryEnabled(assignmentGroup->linkedAreaIds[0]) != 0) {
                auctionState->groupLineupAreaIds[i][0] = assignmentGroup->linkedAreaIds[0];
                linkedAreaCount++;
            }
        }
        if (assignmentGroup->linkedAreaIds[1] != 0) {
            if (WorldMap_IsAreaEntryEnabled(assignmentGroup->linkedAreaIds[1]) != 0) {
                auctionState->groupLineupAreaIds[i][linkedAreaCount] = assignmentGroup->linkedAreaIds[1];
                linkedAreaCount++;
            }
        }
        if (assignmentGroup->linkedAreaIds[2] != 0) {
            if (WorldMap_IsAreaEntryEnabled(assignmentGroup->linkedAreaIds[2]) != 0) {
                auctionState->groupLineupAreaIds[i][linkedAreaCount] = assignmentGroup->linkedAreaIds[2];
                linkedAreaCount++;
            }
        }
        if (assignmentGroup->linkedAreaIds[3] != 0) {
            if (WorldMap_IsAreaEntryEnabled(assignmentGroup->linkedAreaIds[3]) != 0) {
                auctionState->groupLineupAreaIds[i][linkedAreaCount] = assignmentGroup->linkedAreaIds[3];
            }
        }
    }
    i++;
c4:
    if (i < 8) goto b4;
}
