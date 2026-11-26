#include "types.h"
extern u8 *gAuction[];
extern s32 Auction_CountRecordProgressThresholds(s32 i);
s32 Auction_CountRemainingProgressThresholds(void)
{
    s32 n = 0;
    u8 **g = gAuction;
    s32 i = 0;
    goto cond;
body:
    {
        s32 v = *(s8 *)(g[2] + i + 0xd8c);
        if (v != 0)
            n += Auction_CountRecordProgressThresholds(v);
    }
    i++;
cond:
    if (i < 5) goto body;
    return n + (*(s32 *)(gAuction[2] + 0xcc) - *(s8 *)(gAuction[2] + 0x96d));
}
