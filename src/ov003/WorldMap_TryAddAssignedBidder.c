#include "types.h"

extern s32 func_020cad30(u32 a);
extern s32 func_020e88e8(u32 a);
extern void WorldMap_TryAddBidder(s32 a);

void WorldMap_TryAddAssignedBidder(u32 assignmentSlot)
{
    s32 bidderId;
    if (assignmentSlot == 0) return;
    if (func_020cad30(assignmentSlot) == 0) return;
    bidderId = func_020e88e8(assignmentSlot);
    if (bidderId == 0x20) return;
    WorldMap_TryAddBidder(bidderId);
}
