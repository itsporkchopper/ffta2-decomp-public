#include "types.h"
extern void *UnitActor_FindAtTile(void *actorManager, u32 tileX, u32 tileY);
extern u32 UnitActor_GetUnit(void *actor);
u32 UnitActor_FindUnitAtTile(void *actorManager, u32 tileX, u32 tileY)
{
    void *actor = UnitActor_FindAtTile(actorManager, tileX, tileY);
    if (actor == 0) return 0;
    return UnitActor_GetUnit(actor);
}
