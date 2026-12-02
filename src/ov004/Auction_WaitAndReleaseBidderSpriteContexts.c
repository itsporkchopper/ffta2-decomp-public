#include "auction_state.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off

extern AuctionControl gAuction;
typedef struct { u32 pad[3]; void (*yieldCallback)(int); } AuctionTaskCallbackView;

extern int Auction_GetBidderListCount(void);
extern int Auction_IsSpriteCommandQueueEmpty(AuctionSpriteContext *);
extern void Auction_ReleaseSpriteContext(AuctionSpriteContext *);

#pragma opt_strength_reduction off
void Auction_WaitAndReleaseBidderSpriteContexts(AuctionTaskCallbackView *task)
{
/*D*/
    AuctionSpriteContext **contextHandleFields;
    AuctionSpriteContext **releaseHandleFields;
    int done;
    int off;
    int liveContextCount;
    AuctionBidderSpriteState *spriteStates = gAuction.runtime->spriteStates;
    int i;
/*E*/

    i = liveContextCount = 0;
    goto c1;
b1:
    if (spriteStates[i].contextHandle != 0) liveContextCount++;
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
    contextHandleFields = &spriteStates->contextHandle;
    for (;;) {
        done = 0;
        i = 0;
        goto c2;
b2:
        if (*(AuctionSpriteContext **)((u8 *)contextHandleFields + i * 12) != 0) {
            if (Auction_IsSpriteCommandQueueEmpty(*(AuctionSpriteContext **)((u8 *)contextHandleFields + i * 12)) == 1) done++;
        }
        i++;
c2:
        if (i < Auction_GetBidderListCount()) goto b2;
        if (done == liveContextCount) break;
        task->yieldCallback(1);
    }
    i = 0;
    releaseHandleFields = &spriteStates->contextHandle;
    goto c3;
b3:
    off = i * 12;
    if (*(AuctionSpriteContext **)((u8 *)releaseHandleFields + off) != 0) Auction_ReleaseSpriteContext(*(AuctionSpriteContext **)((u8 *)releaseHandleFields + off));
    *(AuctionSpriteContext **)((u8 *)releaseHandleFields + off) = 0;
    i++;
c3:
    if (i < Auction_GetBidderListCount()) goto b3;
}
