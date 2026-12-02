#include "types.h"

extern void Map_GetTileInfo(void *tileInfo, s32 tileX, s32 tileY);
extern void *UnitActorManager_FindActorCoveringTile(void *actorManager, s32 x, s32 y);
extern void *UnitActor_GetUnit(void *actor);
extern s32 Unit_TestKoStatus(void *unit);
extern s32 Map_GetTileInfoSurfaceHeight(void *buf);

s32 UnitActor_CalculateMovementClearanceHeight(void *actorManager, s32 tileX, s32 tileY, void *movingActor)
{
    u32 tileInfo[3];
    s32 occupantClearance;
    void *coveringActor;
    Map_GetTileInfo(tileInfo, tileX, tileY);
    occupantClearance = 0;
    coveringActor = UnitActorManager_FindActorCoveringTile(actorManager, tileX, tileY);
    if (coveringActor != 0 && coveringActor != movingActor) {
        if (Unit_TestKoStatus(UnitActor_GetUnit(movingActor)) == 0) occupantClearance = 0x40;
    }
    return occupantClearance + Map_GetTileInfoSurfaceHeight(tileInfo) + 0x40;
}
