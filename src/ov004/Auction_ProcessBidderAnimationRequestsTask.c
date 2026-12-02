#include "auction_state.h"

extern AuctionControl gAuction;
typedef struct { u32 pad[3]; void (*yieldCallback)(int); } AuctionTaskYieldView;

extern int Auction_GetBidderListCount(void);
extern void Auction_QueueSpriteAnimationCommand(AuctionSpriteContext *, int, int, int, int);

#pragma opt_strength_reduction off
void Auction_ProcessBidderAnimationRequestsTask(AuctionTaskYieldView *task)
{
    int i;

    for (;;) {
        i = 0;
        goto cond;
body:
        {
            AuctionBidderSpriteState *spriteState = gAuction.runtime->spriteStates + i;
            if (spriteState->contextHandle != 0 && spriteState->requestedAnimationId != spriteState->currentAnimationId) {
                spriteState->currentAnimationId = spriteState->requestedAnimationId;
                Auction_QueueSpriteAnimationCommand(spriteState->contextHandle, spriteState->currentAnimationId, 2, 0, 1);
            }
        }
        i++;
cond:
        if (i < Auction_GetBidderListCount()) goto body;
        task->yieldCallback(1);
    }
}
