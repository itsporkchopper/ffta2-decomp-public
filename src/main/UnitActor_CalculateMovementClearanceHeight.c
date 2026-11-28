#include "types.h"

extern void Map_GetTileInfo(void *b);
extern void *UnitActorManager_FindActorCoveringTile(void *a, s32 b, s32 c);
extern void *UnitActor_GetUnit(void *a);
extern s32 Unit_TestStateFlagOne(void *a);
extern s32 Map_GetTileInfoSurfaceHeight(void *b);

s32 UnitActor_CalculateMovementClearanceHeight(void *a, s32 b, s32 c, void *d)
{
    u32 buf[3];
    s32 x;
    void *r;
    Map_GetTileInfo(buf);
    x = 0;
    r = UnitActorManager_FindActorCoveringTile(a, b, c);
    if (r != 0 && r != d) {
        if (Unit_TestStateFlagOne(UnitActor_GetUnit(d)) == 0) x = 0x40;
    }
    return x + Map_GetTileInfoSurfaceHeight(buf) + 0x40;
}
