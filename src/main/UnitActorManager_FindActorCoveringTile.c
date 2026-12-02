#include "types.h"
#include "unit_actor.h"
extern s32 Unit_FootprintContainsTile(u32 unit, u32 originX, u32 originY, u32 tileX, u32 tileY);
extern u32 UnitActor_GetUnit(void *n);
void *UnitActorManager_FindActorCoveringTile(UnitActorManager *actorManager, u32 x, u32 y)
{
    UnitActor *n = actorManager->activeActorHead;
    goto cond;
body:
    {
        u32 actorTileX = (u8)(n->worldX / 32);
        u32 actorTileY = (u8)(n->worldZ / 32);
        if (actorTileX == x && actorTileY == y) return n;
        if (Unit_FootprintContainsTile(UnitActor_GetUnit(n), actorTileX, actorTileY, x, y)) return n;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
