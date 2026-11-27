#include "types.h"

typedef struct G { u8 pad[0x88b0]; s32 w8b0; } G;
typedef struct R { u8 pad[0x2a]; u16 h2a; } R;
extern G *gWorldMap;
extern u8 gAuctionFirstBidderId[];
extern s32 data_021318a8;
extern R *Auction_GetBidderData(void);
extern s32 SaveData_GetFlag(u32 a);
extern s32 Auction_GetBidderListCount(void);

#pragma opt_strength_reduction off
void WorldMap_TryAddBidder(u32 a)
{
    s32 i;
    u32 h = Auction_GetBidderData()->h2a;
    if (h != 0 && SaveData_GetFlag(h) != 0) return;
    i = 0;
    goto cond;
body:
    if (gAuctionFirstBidderId[i] == a) goto done;
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
done:
    if (i != Auction_GetBidderListCount()) return;
    if (i >= gWorldMap->w8b0) return;
    gAuctionFirstBidderId[data_021318a8] = a;
    data_021318a8 = data_021318a8 + 1;
}
