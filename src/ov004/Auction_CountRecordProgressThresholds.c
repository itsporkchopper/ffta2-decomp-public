#include "types.h"
extern u8 *gAuction[];
s32 Auction_CountRecordProgressThresholds(s32 i)
{
    u8 *p;
    s32 n = 0;
    p = *(u8 **)(gAuction[2] + 0x954) + i * 0x1c;
    if (p[0xa]) n++;
    if (p[0xb]) n++;
    if (p[0xc]) n++;
    if (p[0xd]) n++;
    if (p[0xe]) n++;
    if (p[0xf]) n++;
    if (p[0x10]) n++;
    if (p[0x11]) n++;
    return n;
}
