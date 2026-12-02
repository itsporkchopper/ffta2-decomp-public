#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

void UnitActor_SetAnimationLooping(UnitActor *actor, s32 looping)
{
    if (actor->animationEntry == 0) return;
    actor->animationEntry->animation->flags &= ~SPRITE_ANIMATION_FLAG_LOOPING;
    if (looping) actor->animationEntry->animation->flags |= SPRITE_ANIMATION_FLAG_LOOPING;
}
