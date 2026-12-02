#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern u32 SpriteAnim_IsPaused(SpriteAnimation *animation);

u32 UnitActor_IsAnimationPaused(UnitActor *actor)
{
    if (actor->animationEntry == 0) return 1;
    return SpriteAnim_IsPaused(actor->animationEntry->animation);
}
