#include "auction_state.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#include "save_data.h"
extern AuctionControl gAuction;
extern s8 gAuctionSelectedAreaId;
extern u16 gTextSubstitutionToken13MessageId;
extern u8 gAuctionBidderResultFlags[];
extern s32 gAuctionTextToken28Value;
extern s32 gAuctionTextToken27Value;

extern int Auction_GetBidderListCount(void);
extern SaveAuctionState *Auction_GetSavedState(void);
extern int Auction_GetAssignedBidder(int);
extern int Auction_GetAssignmentGroupIndex(int);
extern int Auction_GetAssignmentGroupFlagMaskOne(int);
extern u32 Rand_NextU32(int);
extern void Text_SetPrimaryArgument(int);
extern void Text_SetSecondaryArgument(int);
extern void Auction_PlaySound(u16);
extern int Auction_LoadItemIconAndGetBankIndex(void *, int);
extern void Auction_ShowMessageAndWaitForClose(void *, int, int);
extern void Auction_ReleaseItemIcon(int);
extern void Auction_StoreRecordResultBidder(int, int);

void Auction_PresentAndStoreBidderResult(void *task, int b, int c)
{
    int tiedFirstCount;
    int i;
    int lotItemId;
    int priorBankIndex;
    int messageId;
    SaveAuctionState *savedState;
    AuctionRuntime *runtimeBase;
    int yPlacementOperand;

    Auction_PlaySound(gAuction.runtime->bidderOrder[0].bidderId == 0x20 ? 0x8016 : 0x8017);
    tiedFirstCount = 0;
    i = 0;
    goto c1;
b1:
    if (gAuction.runtime->bidderOrder[0].sortValue == gAuction.runtime->bidderOrder[i].sortValue) tiedFirstCount++;
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
    if (gAuction.runtime->bidderOrder[0].bidderId == 0x20) {
        gTextSubstitutionToken13MessageId = 0x32e8;
        gAuctionBidderResultFlags[gAuction.runtime->currentAreaIndex] = 1;
    } else {
        gTextSubstitutionToken13MessageId = (u16)(gAuction.runtime->bidderOrder[0].bidderId + 0x32c8);
        gAuctionBidderResultFlags[gAuction.runtime->currentAreaIndex] = 0;
    }
    i = 0;
    goto c2;
b2:
    if (gAuction.runtime->bidderOrder[0].bidderId == gAuction.runtime->bidders[i].bidderId) goto d2;
    i++;
c2:
    if (i < Auction_GetBidderListCount()) goto b2;
d2:
    savedState = Auction_GetSavedState();
    lotItemId = savedState->areaLotItemIds[gAuctionSelectedAreaId];
    Text_SetPrimaryArgument(lotItemId);
    Text_SetSecondaryArgument(1);
    priorBankIndex = Auction_LoadItemIconAndGetBankIndex(task, lotItemId);
    if (b) {
        runtimeBase = gAuction.runtime; messageId = runtimeBase->messageIds[0];
    } else if (c) {
        runtimeBase = gAuction.runtime; messageId = runtimeBase->messageIds[6];
    } else if (tiedFirstCount == 1) {
        runtimeBase = gAuction.runtime; messageId = runtimeBase->messageIds[0];
    } else {
        int topBidderId = gAuction.runtime->bidderOrder[0].bidderId;
        if (topBidderId == Auction_GetAssignedBidder(gAuctionSelectedAreaId) ||
            (topBidderId == 0x20 && Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(gAuctionSelectedAreaId)))) {
            runtimeBase = gAuction.runtime; messageId = runtimeBase->messageIds[2];
        } else {
            switch (Rand_NextU32(0) % 3) {
            case 0: runtimeBase = gAuction.runtime; messageId = runtimeBase->messageIds[3]; break;
            case 1: runtimeBase = gAuction.runtime; messageId = runtimeBase->messageIds[4]; break;
            default: runtimeBase = gAuction.runtime; messageId = runtimeBase->messageIds[5]; break;
            }
        }
    }
    gAuctionTextToken28Value = gAuction.runtime->areaCount;
    gAuctionTextToken27Value = gAuction.runtime->currentAreaIndex + 1;
    if (b == 0) {
        runtimeBase->spriteStates[i].requestedAnimationId = 0x19;
        yPlacementOperand = 0x19;
        yPlacementOperand -= 0x400;
    } else {
        yPlacementOperand = 0x30;
    }
    Auction_ShowMessageAndWaitForClose(task, messageId, yPlacementOperand);
    Auction_ReleaseItemIcon(priorBankIndex);
    Auction_StoreRecordResultBidder(gAuctionSelectedAreaId, gAuction.runtime->bidderOrder[0].bidderId);
    savedState->flagBytes[5] |= 0x10;
}
