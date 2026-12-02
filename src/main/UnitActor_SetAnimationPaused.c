#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern void SpriteAnim_SetPaused(SpriteAnimation *animation, u32);

void UnitActor_SetAnimationPaused(UnitActor *actor, u32 paused)
{
    if (actor->animationEntry == 0) return;
    SpriteAnim_SetPaused(actor->animationEntry->animation, paused);
}
