#include "types.h"

void AuctionSub_CopyFirstDetailRowTileBits(u16 *tilemap, s32 rowIndex)
{
    s32 j, i;
    u16 *sourceRow;
    if (rowIndex == 0) return;
    sourceRow = tilemap + 0x41 + 0x80;
    tilemap = tilemap + (rowIndex * 0x80 + 0xc1);
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    {
        u16 sourceEntry = sourceRow[j];
        tilemap[j] &= 0x8000;
        tilemap[j] |= (u16)(sourceEntry & 0xfff);
    }
    j++;
c2:
    if (j < 0x1f) goto b2;
    tilemap += 0x20;
    sourceRow += 0x20;
    i++;
c1:
    if (i < 4) goto b1;
}
