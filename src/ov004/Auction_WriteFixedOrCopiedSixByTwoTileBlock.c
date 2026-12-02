#include "auction_state.h"
typedef struct { u8 pad[0x5a2]; u16 a; } M;
extern AuctionControl gAuction;
#pragma opt_strength_reduction off
void Auction_WriteFixedOrCopiedSixByTwoTileBlock(s32 copyExistingTiles) {
    AuctionMainGraphics *auction = gAuction.mainGraphics;
    u16 *tilemap;
    tilemap = (u16 *)auction->bg0Tilemap.tilemapData;
    if (copyExistingTiles != 0) { copyExistingTiles = 0; goto c2; }
    copyExistingTiles = 0;
    goto c1;
b1:
    ((M *)(tilemap + copyExistingTiles))->a = (copyExistingTiles + 0xb9) | 0x2000;
    ((M *)(tilemap + (copyExistingTiles + 0x20)))->a = (copyExistingTiles + 0xd9) | 0x2000;
    copyExistingTiles++;
c1:
    if (copyExistingTiles < 6) goto b1;
    return;
b2:
    ((M *)(tilemap + copyExistingTiles))->a = ((M *)(tilemap + (copyExistingTiles - 10)))->a;
    ((M *)(tilemap + (copyExistingTiles + 0x20)))->a = ((M *)(tilemap + (copyExistingTiles + 0x16)))->a;
    copyExistingTiles++;
c2:
    if (copyExistingTiles < 6) goto b2;
}
