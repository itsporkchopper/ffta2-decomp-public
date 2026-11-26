#include "types.h"

extern u8 *gAuctionSub;
extern u8 data_021318e4[];
extern s32 data_021318a8;
extern u8 *Auction_GetBidderData(s32);
extern s32 SaveData_GetFlag(s32);
extern s32 func_020e8b6c(void);

#pragma opt_strength_reduction off
void AuctionSub_TryAddBidder(u8 v)
{
    s32 i;
    u8 *p = Auction_GetBidderData(v);
    u32 h = *(u16 *)(p + 0x2a);
    if (h != 0) {
        if (SaveData_GetFlag(h) != 0) return;
    }
    i = 0;
    goto c1;
b1:
    if (data_021318e4[i] == v) goto out;
    i++;
c1:
    if (i < func_020e8b6c()) goto b1;
out:
    if (i != func_020e8b6c()) return;
    if (i >= *(s32 *)(gAuctionSub + 0xc)) return;
    data_021318e4[data_021318a8] = v;
    data_021318a8 = data_021318a8 + 1;
}
#pragma opt_strength_reduction reset
