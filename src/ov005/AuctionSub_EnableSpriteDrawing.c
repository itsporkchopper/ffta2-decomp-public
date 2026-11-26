#include "types.h"

extern u8 *gAuctionSub;

void AuctionSub_EnableSpriteDrawing(void)
{
    *(u32 *)(gAuctionSub + 0x1ac) = 1;
}
