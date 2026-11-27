#include "types.h"

extern u8 *Auction_GetSavedState(void);

void Auction_StoreRecordResultBidder(int a, u8 b)
{
    u8 *p = Auction_GetSavedState();
    p += a;
    p[0x14] = b;
}
