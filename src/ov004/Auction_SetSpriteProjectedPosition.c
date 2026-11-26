#include "types.h"
void Auction_SetSpriteProjectedPosition(u8 *a, u16 x, u16 y, u16 z) {
    *(u16 *)(a + 0x5c) = x;
    *(u16 *)(a + 0x5e) = y;
    *(u16 *)(a + 0x60) = z;
}
