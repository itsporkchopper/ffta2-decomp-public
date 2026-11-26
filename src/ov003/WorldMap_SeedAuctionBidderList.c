#include "types.h"

typedef struct G { u8 pad[0x88ac]; s32 w88ac; s32 w88b0; } G;
typedef struct R { u8 pad[6]; u8 b[6]; } R;
extern G *gWorldMap;
extern R *func_020cb7a8(void);
extern void WorldMap_TryAddAssignedBidder(u32 a);

void WorldMap_SeedAuctionBidderList(void)
{
    R *r = func_020cb7a8();
    gWorldMap->w88ac = r->b[0];
    gWorldMap->w88b0 = r->b[1];
    WorldMap_TryAddAssignedBidder(r->b[2]);
    WorldMap_TryAddAssignedBidder(r->b[3]);
    WorldMap_TryAddAssignedBidder(r->b[4]);
    WorldMap_TryAddAssignedBidder(r->b[5]);
}
