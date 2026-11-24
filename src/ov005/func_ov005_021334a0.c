#include "types.h"

extern u8 *gAuctionSub;
extern void func_021025a8(u8 *, u32, u32);

void func_ov005_021334a0(u32 a)
{
    func_021025a8(gAuctionSub + 0x12c, 0, a);
}
