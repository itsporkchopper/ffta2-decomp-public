#include "map_tile_info.h"
#include "unit_actor.h"
extern BOOL Unit_UsesMovementModeTwo(u32);
extern void UnitActor_GetTilePosition(UnitActor *, u8 *, u8 *);
BOOL UnitActor_IsBelowFlaggedTileSurface(UnitActor *actor)
{
    struct { u8 tileY; u8 tileX; u8 pad[2]; MapTileInfoView tileInfo; } tileProbe;
    if (!Unit_UsesMovementModeTwo(actor->unit)) return 0;
    UnitActor_GetTilePosition(actor, &tileProbe.tileX, &tileProbe.tileY);
    if (!Map_GetTileInfo(&tileProbe.tileInfo, tileProbe.tileX, tileProbe.tileY)) return 0;
    if (!(tileProbe.tileInfo.tileFlags & 2)) return 0;
    if (actor->animationEntry == 0) return 0;
    return actor->worldHeight < (s16)Map_GetTileInfoSurfaceHeight(&tileProbe.tileInfo);
}
