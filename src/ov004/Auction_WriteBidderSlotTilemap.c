#include "auction_state.h"
#pragma opt_loop_invariants off
extern AuctionControl gAuction;
extern u8 gAuctionFirstBidderSlotValue0[];
extern u8 gAuctionFirstBidderSlotValue1[];
extern u8 gAuctionFirstBidderSlotValue2[];
extern u8 gAuctionFirstBidderSlotValue3[];
extern s32 Auction_GetBidderListCount(void);
extern void Auction_WriteTwoDigitTileNumber(u16 *map, s32 x, s32 y, s32 val, u16 base);
extern void Auction_WriteTwoColumnTileBlock(u16 *map, s32 x, s32 y, u16 topTile, u16 bottomTile);
typedef struct { u8 b[8]; } E8;
#pragma opt_strength_reduction off
void Auction_WriteBidderSlotTilemap(void) {
    s32 i;
    s32 j;
    u16 *tilemap;
    tilemap = gAuction.mainGraphics->bg0Tilemap.tilemapData;
    i = 0;
    goto c0;
b0:
    Auction_WriteTwoDigitTileNumber(tilemap, 0x12, i * 2 + 10, ((E8 *)gAuctionFirstBidderSlotValue0)[i].b[0], 0x2d0);
    Auction_WriteTwoDigitTileNumber(tilemap, 0x15, i * 2 + 10, ((E8 *)gAuctionFirstBidderSlotValue1)[i].b[0], 0x2d0);
    Auction_WriteTwoDigitTileNumber(tilemap, 0x18, i * 2 + 10, ((E8 *)gAuctionFirstBidderSlotValue2)[i].b[0], 0x2d0);
    Auction_WriteTwoDigitTileNumber(tilemap, 0x1b, i * 2 + 10, ((E8 *)gAuctionFirstBidderSlotValue3)[i].b[0], 0x2d0);
    i++;
c0:
    if (i < Auction_GetBidderListCount()) goto b0;
    goto co;
ob:
    j = 0;
    goto ci;
ib:
    Auction_WriteTwoColumnTileBlock(tilemap, j * 3 + 0x12, i * 2 + 10, *(u16 *)((u8 *)tilemap + 0x328), *(u16 *)((u8 *)tilemap + 0x368));
    j++;
ci:
    if (j < 4) goto ib;
    i++;
co:
    if (i < 6) goto ob;
}
