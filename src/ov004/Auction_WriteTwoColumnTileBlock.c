#include "types.h"
void Auction_WriteTwoColumnTileBlock(u16 *map, u32 x, u32 y, u16 v, u16 w) {
    u32 idx = x + y * 32;
    u16 *q;
    q = map + idx;
    q[0] = v;
    q[1] = v;
    q[32] = w;
    q[33] = w;
}
