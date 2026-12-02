#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
extern u32 UnitActor_GetUnit(UnitActor *actor);
extern BOOL Unit_IsNeukhiaCore(u32);
extern BOOL Unit_UsesThreeByTwoFootprint(u32);
extern BOOL Unit_UsesThreeByThreeFootprint(u32);
BOOL UnitActor_IsAnimationDirectionCompatible(u32 actor, UnitActorAnimationCacheEntry *cacheEntry, u32 direction)
{
    u32 unit = UnitActor_GetUnit((UnitActor *)actor);
    if (Unit_IsNeukhiaCore(unit) || Unit_UsesThreeByTwoFootprint(unit) || Unit_UsesThreeByThreeFootprint(unit)) return 1;
    return cacheEntry->animation->direction == direction;
}
