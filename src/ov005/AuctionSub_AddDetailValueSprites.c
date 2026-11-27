#include "types.h"
#pragma opt_loop_invariants off

extern u8 *gAuctionSub;
extern u8 *Auction_GetSavedState(void);
extern u8 *Auction_GetGroupRecord(s32);
extern void AuctionSub_AddScaledValueSprites(s32, s32, u8 *, s32);

void AuctionSub_AddDetailValueSprites(void)
{
    u8 *q, *q0;
    s32 i;
    s32 n = 0;
    s32 base = *(s32 *)(gAuctionSub + 0x3e8);
    q0 = Auction_GetSavedState();
    i = 0;
    goto c1;
b1:
    q = q0 + base * 5;
    if (*(s8 *)(q + 0x74 + i) != 0) {
        u8 *s = Auction_GetGroupRecord(*(s8 *)(q + 0x74 + i));
        AuctionSub_AddScaledValueSprites(s[0xa], n, s, 0);
        AuctionSub_AddScaledValueSprites(s[0xb], n, s, 1);
        AuctionSub_AddScaledValueSprites(s[0xc], n, s, 2);
        AuctionSub_AddScaledValueSprites(s[0xd], n, s, 3);
        AuctionSub_AddScaledValueSprites(s[0xe], n, s, 4);
        AuctionSub_AddScaledValueSprites(s[0xf], n, s, 5);
        AuctionSub_AddScaledValueSprites(s[0x10], n, s, 6);
        AuctionSub_AddScaledValueSprites(s[0x11], n, s, 7);
        n++;
    }
    i++;
c1:
    if (i < 5) goto b1;
}
