#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern void UnitActor_SetDoubleAnimationStepEnabled(UnitActor *, u32);
extern void UnitActor_SetAlternateFrameAnimationStepEnabled(UnitActor *, u32);

void UnitActorManager_SetProjectionAlternateFrameStepEnabled(UnitActorManager *actorManager, UnitActor *actor, u32 enabled)
{
    s32 i;
#ifdef BUGFIX
    UnitActor_SetAlternateFrameAnimationStepEnabled(actor, enabled);
#else
    //! @bug Sets the double-step flag on the projection actor's own animation instead of the alternate-frame flag its five projection copies get.
    UnitActor_SetDoubleAnimationStepEnabled(actor, enabled);
#endif
    i = 0;
    goto cond;
body:
    if (actorManager->projectionAnimationEntries[i] != 0) {
        actorManager->projectionAnimationEntries[i]->animation->flags &= ~SPRITE_ANIMATION_FLAG_ALTERNATE_FRAME_STEP;
        if (enabled != 0) {
            actorManager->projectionAnimationEntries[i]->animation->flags |= SPRITE_ANIMATION_FLAG_ALTERNATE_FRAME_STEP;
        }
    }
    i++;
cond:
    if (i < 5) goto body;
}
