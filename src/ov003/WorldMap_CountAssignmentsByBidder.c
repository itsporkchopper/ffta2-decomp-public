#include "world_map_state.h"

extern WorldMapState *gWorldMap;
extern s32 SaveData_GetByteVariable(u32 a);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off

void WorldMap_CountAssignmentsByBidder(void)
{
    s32 assignedBidderId, assignmentVariable, i, k;
    i = 0;
    goto c1;
b1:
    gWorldMap->bidderAssignmentCounts[i] = 0;
    i++;
c1:
    if (i <= 0x20) goto b1;
    i = 0;
    goto c2;
b2:
    assignmentVariable = 0xaa;
    goto c3;
b3:
    assignedBidderId = SaveData_GetByteVariable((u16)assignmentVariable);
    if (assignedBidderId == i) {
        u8 *assignmentCounts = gWorldMap->bidderAssignmentCounts;
        (*(u8 (*)[1])(assignmentCounts + i))[0]++;
    }
    assignmentVariable++;
c3:
    if (assignmentVariable <= 0xbd) goto b3;
    i++;
c2:
    if (i <= 0x1f) goto b2;
}
