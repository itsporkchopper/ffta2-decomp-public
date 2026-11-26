#include "types.h"

extern s32 func_020cad30(u32 a);
extern s32 func_020e88e8(u32 a);
extern void WorldMap_TryAddBidder(s32 a);

void WorldMap_TryAddAssignedBidder(u32 a)
{
    s32 r;
    if (a == 0) return;
    if (func_020cad30(a) == 0) return;
    r = func_020e88e8(a);
    if (r == 0x20) return;
    WorldMap_TryAddBidder(r);
}
