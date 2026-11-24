#include "types.h"
BOOL Auction_IsSpriteCommandQueueEmpty(u8 *context) {
    return *(u32 *)(context + 0x90) == 0;
}
