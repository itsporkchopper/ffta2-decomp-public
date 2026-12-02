#pragma opt_propagation off
#include "types.h"
#include "map_projection.h"
extern s32 abs(s32 x);
extern s32 Map_GetMovementSurfaceHeight(s16 x, s16 y, void *movementProfile);
BOOL Battle_AreTilesWithinOneStepAndHeightLimit(void *movementSurfaceContext, s32 sourceTileX, s32 sourceTileY, s32 targetTileX, u8 targetTileY)
{
    s32 sourceSurfaceHeight, targetSurfaceHeight;
    s32 yy = targetTileY;
    s32 distanceX = abs(sourceTileX - targetTileX);
    s32 distanceY = abs(sourceTileY - yy);
    if (distanceX + distanceY > 1) return 0;
    sourceSurfaceHeight = Map_GetMovementSurfaceHeight(sourceTileX * 32 + 16, sourceTileY * 32 + 16, movementSurfaceContext);
    targetSurfaceHeight = Map_GetSurfaceHeightAtWorldPosition((s16)(targetTileX * 32 + 16), (s16)(yy * 32 + 16));
    { s32 withinHeightLimit; withinHeightLimit = abs(targetSurfaceHeight - sourceSurfaceHeight) > 0x30 ? 0 : (withinHeightLimit = 0, 1); return withinHeightLimit; }
}
