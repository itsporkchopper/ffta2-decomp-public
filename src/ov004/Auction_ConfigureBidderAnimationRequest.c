#include "auction_state.h"

extern AuctionControl gAuction;

void Auction_ConfigureBidderAnimationRequest(int bidderIndex)
{
    AuctionBidderSpriteState *spriteState;
    int newBidderState;
    int countdownFrames;
    int animationId;
    u8 *auctionState;

    auctionState = ((u8 *)gAuction.runtime);
    spriteState = gAuction.runtime->spriteStates + bidderIndex;
    newBidderState = countdownFrames = 0;
    switch (*(u32 *)(auctionState + bidderIndex * 4u + 0x68u)) {
    case 0: animationId = 3; break;
    case 1: animationId = 1; break;
    case 2: animationId = 9; break;
    case 3:
        if (*(s8 *)(auctionState + bidderIndex + 0x92u) != 100) {
            newBidderState = 5;
            countdownFrames = (s32)(*(u32 *)(auctionState + *(s8 *)(auctionState + 0x96d) * 4 + 0xf0) - *(u32 *)(auctionState + 0x60));
        }
        animationId = 6;
        break;
    case 4:
    case 5: animationId = 0x12; break;
    default: animationId = 0; break;
    }
    if (*(s8 *)(auctionState + bidderIndex + 0x8cu) != 0) animationId = 0;
    spriteState->requestedAnimationId = animationId;
    gAuction.runtime->rankEffectPending[bidderIndex] = 0;
    gAuction.runtime->bidderState[bidderIndex] = newBidderState;
    gAuction.runtime->countdownReload[bidderIndex] = countdownFrames;
    gAuction.runtime->countdown[bidderIndex] = countdownFrames;
}
