#include "types.h"
extern u32 gAuctionSpriteSystem;
BOOL Auction_IsSpriteSystemReady(void) {
    return gAuctionSpriteSystem != 0;
}
