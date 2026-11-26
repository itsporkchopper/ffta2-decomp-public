#include "types.h"

extern void Auction_ResetBidderCountTransferState(int);

void Auction_ResetAllBidderCountTransferStates(void)
{
    int i = 0;
    goto c;
b:
    Auction_ResetBidderCountTransferState(i);
    i++;
c:
    if (i < 6) goto b;
}
