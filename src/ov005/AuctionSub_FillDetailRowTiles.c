#include "types.h"

void AuctionSub_FillDetailRowTiles(u16 *buf, s32 a)
{
    s32 j, i;
    u16 *src;
    if (a == 0) return;
    src = buf + 0xa1;
    buf = buf + (a * 0x80 + 0xc1);
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    buf[j] = *src;
    j++;
c2:
    if (j < 0x1f) goto b2;
    buf += 0x20;
    i++;
c1:
    if (i < 4) goto b1;
}
