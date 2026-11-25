#include "types.h"
extern void func_020cad14(u32 a);
extern void WorldMap_RefreshAuctionLineup(u32 a);
u32 WorldMap_PrepareLinkedAreaExit(u8 *p)
{
    u32 r = p[3];
    if (r == 0) {
        return 0;
    }
    func_020cad14(r);
    WorldMap_RefreshAuctionLineup(r);
    return r;
}
