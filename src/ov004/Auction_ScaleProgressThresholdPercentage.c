#include "types.h"
extern u8 *gAuction[];
s32 Auction_ScaleProgressThresholdPercentage(s32 a)
{
    if (a == 0) return -1;
    return (a * *(s32 *)(gAuction[2] + 0x64)) / 100;
}
