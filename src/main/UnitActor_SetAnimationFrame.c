#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
extern void SpriteAnim_SetFrame(SpriteAnimation *animation, s32 commandIndex);
void UnitActor_SetAnimationFrame(UnitActor *actor, s32 commandIndex)
{
    UnitActorAnimationCacheEntry *entry = actor->animationEntry;
    if (entry == 0) return;
    SpriteAnim_SetFrame(entry->animation, commandIndex);
}
