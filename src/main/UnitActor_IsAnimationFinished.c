#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern u32 SpriteAnim_IsFinished(SpriteAnimation *animation);

u32 UnitActor_IsAnimationFinished(UnitActor *actor)
{
    if (actor->animationEntry == 0) return 1;
    return SpriteAnim_IsFinished(actor->animationEntry->animation);
}
