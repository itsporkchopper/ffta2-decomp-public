#include "auction_state.h"
extern void Auction_ProcessSpriteCommandQueue(AuctionSpriteSystem *spriteSystem, AuctionSpriteContext *context);
void Auction_ProcessSpriteCommandQueues(AuctionSpriteSystem *spriteSystem) {
    AuctionSpriteContext *context = spriteSystem->contextList;
    goto cond;
body:
    Auction_ProcessSpriteCommandQueue(spriteSystem, context);
    context = context->next;
cond:
    if (context != 0) goto body;
}
