#include "types.h"

void AuctionSub_FillDetailRowTiles(u16 *tilemap, s32 rowIndex)
{
    s32 j, i;
    u16 *sourceRow;
    if (rowIndex == 0) return;
    sourceRow = tilemap + 0xa1;
    tilemap = tilemap + (rowIndex * 0x80 + 0xc1);
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    tilemap[j] = *sourceRow;
    j++;
c2:
    if (j < 0x1f) goto b2;
    tilemap += 0x20;
    i++;
c1:
    if (i < 4) goto b1;
}
