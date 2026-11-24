#include "types.h"

extern u8 *gAuctionSub;

void func_ov005_021330c4(void)
{
    *(u32 *)(gAuctionSub + 0x1ac) = 1;
}
