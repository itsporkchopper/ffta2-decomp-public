#include "auction_state.h"
extern void Auction_DrawSpriteAnimations(SpriteAnimManager *animationManager);
void Auction_DrawSpriteSystemTask(u8 *task) {
    Auction_DrawSpriteAnimations(&(*(AuctionSpriteSystem **)(task + 8))->spriteAnimManager);
}
