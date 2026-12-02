#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

void UnitActor_SetAlternateFrameAnimationStepEnabled(UnitActor *actor, u32 enabled)
{
    if (actor->animationEntry == 0) return;
    actor->animationEntry->animation->flags &= ~SPRITE_ANIMATION_FLAG_ALTERNATE_FRAME_STEP;
    if (enabled == 0) return;
    actor->animationEntry->animation->flags |= SPRITE_ANIMATION_FLAG_ALTERNATE_FRAME_STEP;
}
