#include "auction_state.h"
extern void Auction_ProcessSpriteCommandQueues(AuctionSpriteSystem *spriteSystem);
extern void SpriteResource_PurgeUnusedGraphics(SpriteResourceCache *cache);
extern void SpriteResource_UpdateLoads(SpriteResourceCache *cache);
extern void SpriteAnim_UpdateAll(SpriteAnimManager *manager);
void Auction_UpdateSpriteSystemTask(u8 *task) {
    AuctionSpriteSystem *spriteSystem = *(AuctionSpriteSystem **)(task + 8);
    Auction_ProcessSpriteCommandQueues(spriteSystem);
    SpriteResource_PurgeUnusedGraphics(&spriteSystem->resourceCache);
    SpriteResource_UpdateLoads(&spriteSystem->resourceCache);
    SpriteAnim_UpdateAll(&spriteSystem->spriteAnimManager);
}
