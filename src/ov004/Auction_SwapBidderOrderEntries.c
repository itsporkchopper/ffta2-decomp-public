#include "types.h"

typedef struct { s8 bidderId; s32 value; } BidderOrderEntry;

void Auction_SwapBidderOrderEntries(BidderOrderEntry *orderEntries, int firstIndex, int secondIndex)
{
    s8 secondBidderId = orderEntries[secondIndex].bidderId;
    s8 firstBidderId = orderEntries[firstIndex].bidderId;
    s32 secondValue = orderEntries[secondIndex].value;
    orderEntries[secondIndex].bidderId = firstBidderId;
    orderEntries[secondIndex].value = orderEntries[firstIndex].value;
    orderEntries[firstIndex].bidderId = secondBidderId;
    orderEntries[firstIndex].value = secondValue;
}
