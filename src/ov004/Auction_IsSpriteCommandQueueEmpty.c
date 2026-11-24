#include "types.h"
BOOL Auction_IsSpriteCommandQueueEmpty(u8 *a) {
    return *(u32 *)(a + 0x90) == 0;
}
