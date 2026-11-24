#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G gAuction;

u32 Auction_GetBidderSlotValue(s32 a, s32 b)
{
    u8 *base = gAuction.q + 0x114 + a * 0x118;
    u8 *e = ((u8 **)base)[b];
    if (e != 0 && *e != 0) {
        if (((s8 *)(base + b))[0x14] == 0) return *e;
    }
    return 0;
}
