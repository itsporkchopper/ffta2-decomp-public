#include "types.h"

void AuctionSub_CopyFirstDetailRowTileBits(u16 *buf, s32 a)
{
    s32 j, i;
    u16 *q;
    if (a == 0) return;
    q = buf + 0x41 + 0x80;
    buf = buf + (a * 0x80 + 0xc1);
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    {
        u16 t = q[j];
        buf[j] &= 0x8000;
        buf[j] |= (u16)(t & 0xfff);
    }
    j++;
c2:
    if (j < 0x1f) goto b2;
    buf += 0x20;
    q += 0x20;
    i++;
c1:
    if (i < 4) goto b1;
}
