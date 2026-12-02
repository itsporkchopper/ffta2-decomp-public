#include "types.h"
extern void WorldMap_EnableAreaEntry(u32 n);
extern void WorldMap_RefreshAuctionLineup(u32 a);
u32 WorldMap_PrepareLinkedAreaExit(u8 *p)
{
    u32 linkedAreaId = p[3];
    if (linkedAreaId == 0) {
        return 0;
    }
    WorldMap_EnableAreaEntry(linkedAreaId);
    WorldMap_RefreshAuctionLineup(linkedAreaId);
    return linkedAreaId;
}
