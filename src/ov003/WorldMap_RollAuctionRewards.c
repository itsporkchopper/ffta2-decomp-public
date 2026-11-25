#include "types.h"
extern u32 func_020e8a70(u32 a);
extern void WorldMap_RollAuctionAreaReward(u32 a);
extern void WorldMap_RollAuctionReward(u32 a, u32 b);
void WorldMap_RollAuctionRewards(u8 *a, u32 b)
{
    if (func_020e8a70(b) == 0) {
        return;
    }
    WorldMap_RollAuctionAreaReward(a[8]);
    WorldMap_RollAuctionAreaReward(a[9]);
    WorldMap_RollAuctionAreaReward(a[10]);
    WorldMap_RollAuctionAreaReward(a[11]);
    WorldMap_RollAuctionReward(b, a[0]);
}
