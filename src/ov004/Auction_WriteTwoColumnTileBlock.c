#include "types.h"
void Auction_WriteTwoColumnTileBlock(u16 *tilemap, u32 x, u32 y, u16 topTile, u16 bottomTile) {
    u32 tileOffset = x + y * 32;
    u16 *tileCells;
    tileCells = tilemap + tileOffset;
    tileCells[0] = topTile;
    tileCells[1] = topTile;
    tileCells[32] = bottomTile;
    tileCells[33] = bottomTile;
}
