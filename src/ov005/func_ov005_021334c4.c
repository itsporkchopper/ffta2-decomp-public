#include "types.h"

extern u8 *gAuctionSub;
extern void func_021025a8(u8 *, u32, u32);

void func_ov005_021334c4(u32 a)
{
    func_021025a8(gAuctionSub + 0xb4, 0, a);
    func_021025a8(gAuctionSub + 0xdc, 2, a);
    func_021025a8(gAuctionSub + 0x104, 2, a);
    func_021025a8(gAuctionSub + 0x12c, 0, a);
}
