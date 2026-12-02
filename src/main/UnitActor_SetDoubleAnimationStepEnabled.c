#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

void UnitActor_SetDoubleAnimationStepEnabled(UnitActor *actor, u32 enabled)
{
    if (actor->animationEntry == 0) return;
    actor->animationEntry->animation->flags &= ~SPRITE_ANIMATION_FLAG_DOUBLE_STEP;
    if (enabled == 0) return;
    actor->animationEntry->animation->flags |= SPRITE_ANIMATION_FLAG_DOUBLE_STEP;
}
