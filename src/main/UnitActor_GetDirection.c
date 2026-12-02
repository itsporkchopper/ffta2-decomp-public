#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
extern u32 UnitActor_GetUnit(u8 *);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
u8 UnitActor_GetDirection(UnitActor *actor)
{
    u32 unit = UnitActor_GetUnit((u8 *)actor);
    UnitActorAnimationCacheEntry *entry = actor->animationEntry;
    if (entry != 0) return entry->animation->displayDirection;
    return Unit_GetBattleSlotProperty(unit, 0x30);
}
