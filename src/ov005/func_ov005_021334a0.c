#include "types.h"

extern u8 *gAuctionSub;
extern void MenuGraphics_ReleaseSubBgTilemap(u8 *, u32, u32);

void func_ov005_021334a0(u32 a)
{
    MenuGraphics_ReleaseSubBgTilemap(gAuctionSub + 0x12c, 0, a);
}
