#include "auction_state.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off

typedef struct {
    u8 pad0[0x12];
    s8 b12;
    s8 bidderId;
    u8 arr14[4];
    struct {
        s8 used;
        u8 pad[3];
        s32 b;
        s32 c;
        s32 d;
    } slots[16];
} BidderRecordView;

typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionTaskCallbackView;

extern AuctionControl gAuction;
extern s8 gAuctionSelectedAreaId;
extern s32 Auction_GetEffectiveAssignmentCode(s32);
extern s32 Auction_GetBidderListCount(void);
extern s32 Auction_HasPendingBidderNodeMotion(void);

void Auction_RunConfiguredBidderCountTransfer(AuctionTaskCallbackView *task)
{
    s32 remainingTransferCount = (gAuction.runtime->actionChoiceData)[0x14];
    s32 want;
    s32 i;
    if (remainingTransferCount == 0) return;
    want = Auction_GetEffectiveAssignmentCode(gAuctionSelectedAreaId);
    i = 0;
    goto c;
b:
    {
        BidderRecordView *bidderRecord = (BidderRecordView *)((u8 *)&gAuction.runtime->bidders[i]);
        if (bidderRecord->bidderId == want) {
            s32 j;
            s32 zero;
            s32 k;
            s32 n = bidderRecord->b12;
            i = 0;
            want = 1;
            if (n + remainingTransferCount >= 0x22) remainingTransferCount = 0x22 - n;
            zero = 0;
            k = zero;
            goto c3;
b3:
            j = k;
            goto c4;
b4:
            {
                if (bidderRecord->slots[j].used == 0) {
                    bidderRecord->slots[j].used = want;
                    bidderRecord->slots[j].b = 0x140000;
                    bidderRecord->slots[j].d = i * 4;
                    bidderRecord->slots[j].c = zero;
                    i++;
                    remainingTransferCount--;
                    if (remainingTransferCount == 0) goto c3;
                }
            }
            j++;
c4:
            if (j < 16) goto b4;
c3:
            if (remainingTransferCount != 0) goto b3;
            goto out;
        }
    }
    i++;
c:
    if (i < Auction_GetBidderListCount()) goto b;
out:
    for (;;) {
        if (Auction_HasPendingBidderNodeMotion() == 0) return;
        task->yieldCallback(1);
    }
}
