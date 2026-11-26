#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;

#pragma opt_strength_reduction off
void Auction_ResetBidderSchedulingState(void)
{
    int i = 0;
    int z = i;
    goto cond;
body:
    *(u8 *)(gAuction.p + i + 0x80) = z;
    *(u8 *)(gAuction.p + i + 0x8c) = z;
    *(u8 *)(gAuction.p + i + 0x86) = z;
    *(u8 *)(gAuction.p + i + 0x92) = z;
    *(u32 *)(gAuction.p + i * 4 + 0x98) = z;
    *(u32 *)(gAuction.p + i * 4 + 0xb0) = z;
    i++;
cond:
    if (i < 6) goto body;
}
