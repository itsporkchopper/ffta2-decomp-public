#include "types.h"

void AuctionSub_SetDetailRowPalette(u16 *buf, s32 a, u32 pal)
{
    s32 j, i;
    buf = buf + (a * 0x80 + 0xc1);
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    buf[j] &= 0xfff;
    buf[j] |= pal << 12;
    j++;
c2:
    if (j < 0x1f) goto b2;
    buf += 0x20;
    i++;
c1:
    if (i < 4) goto b1;
}
