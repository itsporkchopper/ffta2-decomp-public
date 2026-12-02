#include "types.h"
typedef struct { s8 x, y; } RayDirectionOffset;
typedef struct { RayDirectionOffset p[4]; } CardinalRayDirections;
const CardinalRayDirections gBattleCardinalHeightRayDirections = {{
    {-1, 0},
    {0, 1},
    {1, 0},
    {0, -1},
}};
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern s32 Battle_CollectHeightLimitedRayTiles(void *tilePairsOut, s32 movementProfile, s32 sourceTileX, s32 sourceTileY, s32 dx, s32 dy, s32 range, s32 flag);
#pragma opt_strength_reduction off
/* Keep separate indexed loads for the two axes. */
#pragma opt_loop_invariants off
s32 Battle_CollectCardinalHeightLimitedRayTiles(u16 *tilePairsOut, s32 unit, s32 sourceTileX, s32 sourceTileY, s32 range, s32 f) {
    u32 i;
    s32 tileCount = 0;
    CardinalRayDirections rayDirections = gBattleCardinalHeightRayDirections;
    s32 movementProfile;
    movementProfile = Unit_GetBattleSlotProperty(unit, 0x45);
    i = 0;
    goto cond;
body:
    tileCount += Battle_CollectHeightLimitedRayTiles(
        tilePairsOut == 0 ? 0 : tilePairsOut + tileCount, movementProfile,
        sourceTileX, sourceTileY, rayDirections.p[i].x, rayDirections.p[i].y, range, f);
    i++;
cond:
    if (i < 4) goto body;
    return tileCount;
}
