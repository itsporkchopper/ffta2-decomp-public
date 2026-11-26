#include "types.h"

extern s32 func_020cad30(s32);
extern s32 func_020e88e8(s32);
extern void AuctionSub_TryAddBidder(s32);

void AuctionSub_TryAddAssignedBidder(s32 v)
{
    s32 r;
    if (v == 0) return;
    if (func_020cad30(v) == 0) return;
    r = func_020e88e8(v);
    if (r == 0x20) return;
    AuctionSub_TryAddBidder(r);
}
