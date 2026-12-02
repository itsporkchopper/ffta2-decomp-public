#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern u32 SpriteAnim_IsLooping(SpriteAnimation *animation);

u32 UnitActor_IsAnimationLooping(UnitActor *actor)
{
    if (actor->animationEntry == 0) return 0;
    return SpriteAnim_IsLooping(actor->animationEntry->animation);
}
