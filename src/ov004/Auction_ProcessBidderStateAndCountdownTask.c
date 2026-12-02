#include "auction_state.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

extern AuctionControl gAuction;
typedef struct { u32 pad[3]; void (*yieldCallback)(int); } AuctionTaskYieldView;

extern int Auction_GetBidderListCount(void);
extern void Auction_QueueBidderStateIndicator(AuctionTaskYieldView *, int, int, int);
extern void Auction_ConfigureBidderAnimationRequest(int);


void Auction_ProcessBidderStateAndCountdownTask(AuctionTaskYieldView *task)
{
    int i;
    int newState;
    int state;
    int oldState;

    for (;;) {
        if (gAuction.runtime->unk_09a0 == 0) {
            i = 0;
            goto cond;
body:
            {
                AuctionRuntime *auctionState = gAuction.runtime;
                s8 *bidderStates = auctionState->bidderState;
                newState = bidderStates[i];
                oldState = auctionState->queuedBidderState[i];
                if (oldState != newState) {
                    auctionState->queuedBidderState[i] = newState;
                    state = gAuction.runtime->queuedBidderState[i];
                    if (i == 0) {
                        if (state == 3) Auction_QueueBidderStateIndicator(task, i, state, gAuction.runtime->countdownReload[i]);
                    } else if (state != 0) {
                        Auction_QueueBidderStateIndicator(task, i, state, gAuction.runtime->countdownReload[i]);
                    }
                }
            }
            if (gAuction.runtime->countdown[i] != 0) {
                gAuction.runtime->countdown[i]--;
                if (gAuction.runtime->countdown[i] == 0) Auction_ConfigureBidderAnimationRequest(i);
            }
            i++;
cond:
            if (i < Auction_GetBidderListCount()) goto body;
        }
        task->yieldCallback(1);
    }
}
