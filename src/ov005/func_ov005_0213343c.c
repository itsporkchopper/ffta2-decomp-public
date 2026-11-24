#include "types.h"

extern u8 *gAuctionSub;
extern void func_02101f00(u8 *, u32);
extern void func_0210221c(u8 *, u32, u32);
extern void func_02101ea8(u8 *, u32);

void func_ov005_0213343c(u32 a)
{
    func_02101f00(gAuctionSub + 0x48, a);
    func_02101f00(gAuctionSub + 0x6c, a);
    func_0210221c(gAuctionSub + 0x90, 0, a);
    func_02101ea8(gAuctionSub + 0x188, a);
}
