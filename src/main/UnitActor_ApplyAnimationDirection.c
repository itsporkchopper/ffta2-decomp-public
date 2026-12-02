#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
extern u32 UnitActor_GetUnit(UnitActor *actor);
extern BOOL Unit_UsesFixedSpriteFacing(u32);
extern void Unit_GetBattleSlotProperty(u32, u32);
extern void SpriteAnim_SetDirection(SpriteAnimation *animation, u32);
void UnitActor_ApplyAnimationDirection(u32 actor, UnitActorAnimationCacheEntry *cacheEntry, u32 direction, u32 updateLogicalDirection)
{
    u32 unit = UnitActor_GetUnit((UnitActor *)actor);
    if (Unit_UsesFixedSpriteFacing(unit)) Unit_GetBattleSlotProperty(unit, 0x30);
    SpriteAnim_SetDirection(cacheEntry->animation, direction);
    if (updateLogicalDirection) cacheEntry->animation->displayDirection = direction;
}
