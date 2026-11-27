#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern int Auction_GetBidderListCount(void);

#pragma opt_strength_reduction off
void Auction_ApplyPendingBidderCountTransfers(void)
{
    int i = 0;
    int z = i;
    int j = i;
    goto c1;
b1:
    {
        u8 *row = gAuction.p + 0x114 + i * 0x118;
        j = 0;
        goto c2;
b2:
        {
            u8 *e = row + j * 16;
            if (*(s8 *)(e + 0x18) != 0) {
                *(s8 *)(e + 0x18) = z;
                *(s8 *)(row + 0x12) = *(s8 *)(row + 0x12) + 1;
            }
        }
        j++;
c2:
        if (j < 16) goto b2;
    }
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
}
