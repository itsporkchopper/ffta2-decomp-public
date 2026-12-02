#include "types.h"

void AuctionSub_SetDetailRowPalette(u16 *tilemap, s32 rowIndex, u32 paletteBank)
{
    s32 j, i;
    tilemap = tilemap + (rowIndex * 0x80 + 0xc1);
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    tilemap[j] &= 0xfff;
    tilemap[j] |= paletteBank << 12;
    j++;
c2:
    if (j < 0x1f) goto b2;
    tilemap += 0x20;
    i++;
c1:
    if (i < 4) goto b1;
}
