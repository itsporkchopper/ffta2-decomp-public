#include "types.h"

extern u8 *gAuctionSub;
extern void func_020e8a70(u32);

void func_ov005_021335f8(void)
{
    func_020e8a70(*(u32 *)(gAuctionSub + 0x3e8));
}
