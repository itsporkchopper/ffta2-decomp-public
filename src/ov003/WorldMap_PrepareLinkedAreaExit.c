#include "types.h"
extern void WorldMap_EnableAreaEntry(u32 a);
extern void WorldMap_RefreshAuctionLineup(u32 a);
u32 WorldMap_PrepareLinkedAreaExit(u8 *p)
{
    u32 r = p[3];
    if (r == 0) {
        return 0;
    }
    WorldMap_EnableAreaEntry(r);
    WorldMap_RefreshAuctionLineup(r);
    return r;
}
