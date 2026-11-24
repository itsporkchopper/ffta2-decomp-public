#include "types.h"
extern void Auction_DrawSpriteAnimations(u8 *a);
void Auction_DrawSpriteSystemTask(u8 *p) {
    Auction_DrawSpriteAnimations(*(u8 **)(p + 8) + 0x1ec + 0x3c00);
}
