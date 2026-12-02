#include "types.h"
extern u8 *UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern u32 UnitActor_IsQueueEmpty(u8 *);
u32 UnitActor_IsQueueEmptyByUnit(u8 *actorManager, u32 unit)
{
    u8 *actor = UnitActor_FindByUnit(actorManager, unit);
    if (actor == 0) return 1;
    return UnitActor_IsQueueEmpty(actor);
}
