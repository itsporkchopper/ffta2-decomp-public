#include "types.h"

extern u8 *gAuctionSub;
extern u8 *Auction_GetSavedState(void);
extern u8 *Auction_GetGroupRecord(s32);
extern void AuctionSub_WriteTwoDigitTiles(void *, s32, s32, s32);

void AuctionSub_WriteDetailByteTotals(void *buf)
{
    u16 a, b, c;
    s32 i;
    u8 *q;
    q = Auction_GetSavedState();
    a = 0;
    b = 0;
    c = 0;
    i = 0;
    goto c1;
b1:
    {
        s32 v;
        u8 *s;
        u8 *r = q + *(s32 *)(gAuctionSub + 0x3e8) * 5;
        v = *(s8 *)(r + 0x74 + i);
        if (v == 0) goto out;
        s = Auction_GetGroupRecord(v);
        a = a + s[5];
        b = b + s[4];
        c = c + s[3];
    }
    i++;
c1:
    if (i < 5) goto b1;
out:
    AuctionSub_WriteTwoDigitTiles(buf, 0x10, 3, a);
    AuctionSub_WriteTwoDigitTiles(buf, 0x16, 3, b);
    AuctionSub_WriteTwoDigitTiles(buf, 0x1c, 3, c);
}
