#include "types.h"
void Auction_SetSpritePolygonId(u8 *a, u32 v) {
    *(u32 *)(a + 0x84) = v;
}
